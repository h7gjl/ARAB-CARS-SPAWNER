#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "plugin_common.h"
#include "menu_runtime_bridge.h"
#include <GoldHEN.h>
#include <orbis/Pad.h>
#include <orbis/VideoOut.h>

attr_public const char *g_pluginName = "arab_cars_spawner";
attr_public const char *g_pluginDesc = "Arabic vehicle menu input bootstrap for GTA V Story Mode";
attr_public const char *g_pluginAuth = "Noor Al-Din Ahmad Al-Salayta";
attr_public uint32_t g_pluginVersion = 0x00000101;

typedef int32_t (*UserServiceInitializeFn)(void *);
typedef int32_t (*UserServiceGetInitialUserFn)(int32_t *);
typedef int32_t (*UserServiceTerminateFn)(void);
typedef int32_t (*PadInitFn)(void);
typedef int32_t (*PadOpenFn)(int32_t, int32_t, int32_t, void *);
typedef int32_t (*PadReadStateFn)(int32_t, OrbisPadData *);
typedef int32_t (*PadCloseFn)(int32_t);

static int g_stop_requested = 0;
static int g_thread_started = 0;
static OrbisPthread g_input_thread;
static int g_pad_handle = -1;
static int g_pad_module = -1;
static int g_user_module = -1;
static int g_frame_hook_installed = 0;
static int g_video_out_hook_installed = 0;
static volatile int g_first_frame_logged = 0;
static volatile uint32_t g_flip_log_count = 0;
static volatile uint32_t g_video_register_log_count = 0;

/*
 * Diagnostic-only GNM submit hook.
 * This observes the frame submission path and immediately chains to the
 * original function. It deliberately does not alter command buffers,
 * render state, or game memory.
 */
int32_t sceGnmSubmitAndFlipCommandBuffers(uint32_t count,
    void *dcbGpuAddrs[], uint32_t *dcbSizesInBytes,
    void *ccbGpuAddrs[], uint32_t *ccbSizesInBytes,
    uint32_t videoOutHandle, uint32_t displayBufferIndex,
    uint32_t flipMode, int64_t flipArg);

HOOK_INIT(sceGnmSubmitAndFlipCommandBuffers);

/* E3 probe: observe VideoOut buffer registration metadata without writing to it. */
int32_t sceVideoOutRegisterBuffers(int32_t handle, int32_t startIndex,
    void * const *addresses, int32_t bufferNum,
    const OrbisVideoOutBufferAttribute *attribute);
HOOK_INIT(sceVideoOutRegisterBuffers);

static int32_t sceVideoOutRegisterBuffers_hook(int32_t handle, int32_t startIndex,
    void * const *addresses, int32_t bufferNum,
    const OrbisVideoOutBufferAttribute *attribute)
{
    uint32_t log_index = __atomic_fetch_add(&g_video_register_log_count, 1, __ATOMIC_RELAXED);
    if (log_index < 8) {
        if (attribute != NULL) {
            final_printf("[ARAB CARS SPAWNER] E3 register[%u] handle=%d start=%d count=%d fmt=0x%x tiling=%u aspect=%u width=%u height=%u pitch=%u\n",
                log_index, handle, startIndex, bufferNum, (uint32_t)attribute->format,
                (uint32_t)attribute->tmode, (uint32_t)attribute->aspect,
                attribute->width, attribute->height, attribute->pixelPitch);
        } else {
            final_printf("[ARAB CARS SPAWNER] E3 register[%u] handle=%d start=%d count=%d attribute=null\n",
                log_index, handle, startIndex, bufferNum);
        }
        if (addresses != NULL) {
            int32_t count = bufferNum < 4 ? bufferNum : 4;
            for (int32_t i = 0; i < count; ++i)
                final_printf("[ARAB CARS SPAWNER] E3 buffer[%d]=%p\n", i, addresses[i]);
        }
    }

    return HOOK_CONTINUE(sceVideoOutRegisterBuffers,
        int32_t(*)(int32_t, int32_t, void * const *, int32_t,
                   const OrbisVideoOutBufferAttribute *),
        handle, startIndex, addresses, bufferNum, attribute);
}


static int32_t sceGnmSubmitAndFlipCommandBuffers_hook(uint32_t count,
    void *dcbGpuAddrs[], uint32_t *dcbSizesInBytes,
    void *ccbGpuAddrs[], uint32_t *ccbSizesInBytes,
    uint32_t videoOutHandle, uint32_t displayBufferIndex,
    uint32_t flipMode, int64_t flipArg)
{
    if (!__atomic_exchange_n(&g_first_frame_logged, 1, __ATOMIC_ACQ_REL)) {
        final_printf("[ARAB CARS SPAWNER] GNM frame-submit hook reached.\n");
    }

    /*
     * E2 probe: capture the presentation identifiers passed to the official
     * GNM submit entry point. This is observational only; no command data is changed.
     */
    uint32_t flip_log_index = __atomic_fetch_add(&g_flip_log_count, 1, __ATOMIC_RELAXED);
    if (flip_log_index < 8) {
        final_printf("[ARAB CARS SPAWNER] E2 flip[%u] videoOut=%u buffer=%u mode=%u dcb_count=%u\\n",
            flip_log_index, videoOutHandle, displayBufferIndex, flipMode, count);
    }

    /* Single consumer for the input-to-frame SPSC queue. State only; no drawing. */
    uint32_t menu_events = arab_cars_menu_frame_tick();
    if (menu_events != ARAB_CARS_MENU_EVENT_NONE) {
        ArabCarsMenuView view;
        if (arab_cars_menu_get_view(&view) == 0) {
            uint32_t selected_row = view.selected_index < view.row_count ? view.selected_index : 0;
            const char *selected_id = view.row_count ? view.rows[selected_row].id : "none";
            final_printf("[ARAB CARS SPAWNER] menu event=0x%x open=%u selected=%u id=%s\n",
                menu_events, view.is_open, view.selected_index, selected_id);
        }
    }

    return HOOK_CONTINUE(sceGnmSubmitAndFlipCommandBuffers,
        int32_t(*)(uint32_t, void **, uint32_t *, void **, uint32_t *,
                   uint32_t, uint32_t, uint32_t, int64_t),
        count, dcbGpuAddrs, dcbSizesInBytes, ccbGpuAddrs, ccbSizesInBytes,
        videoOutHandle, displayBufferIndex, flipMode, flipArg);
}

static int resolve_symbol(int module, const char *name, void **out)
{
    if (module < 0 || !out)
        return -1;
    *out = NULL;
    return sceKernelDlsym(module, name, out);
}

static void *input_worker(void *unused)
{
    (void)unused;

    UserServiceInitializeFn user_init = NULL;
    UserServiceGetInitialUserFn get_initial_user = NULL;
    UserServiceTerminateFn user_terminate = NULL;
    PadInitFn pad_init = NULL;
    PadOpenFn pad_open = NULL;
    PadReadStateFn pad_read_state = NULL;
    PadCloseFn pad_close = NULL;

    int32_t user_id = -1;
    OrbisPadData state;
    bool user_service_initialized = false;

    g_user_module = sceKernelLoadStartModule("libSceUserService.sprx", 0, NULL, 0, NULL, NULL);
    if (g_user_module < 0 ||
        resolve_symbol(g_user_module, "sceUserServiceInitialize", (void **)&user_init) != 0 ||
        resolve_symbol(g_user_module, "sceUserServiceGetInitialUser", (void **)&get_initial_user) != 0 ||
        resolve_symbol(g_user_module, "sceUserServiceTerminate", (void **)&user_terminate) != 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: user service symbols unavailable");
        return NULL;
    }

    if (user_init(NULL) == 0)
        user_service_initialized = true;

    if (get_initial_user(&user_id) != 0 || user_id < 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: could not identify active PS4 user");
        if (user_service_initialized && user_terminate)
            user_terminate();
        return NULL;
    }

    g_pad_module = sceKernelLoadStartModule("libScePad.sprx", 0, NULL, 0, NULL, NULL);
    if (g_pad_module < 0 ||
        resolve_symbol(g_pad_module, "scePadInit", (void **)&pad_init) != 0 ||
        resolve_symbol(g_pad_module, "scePadOpen", (void **)&pad_open) != 0 ||
        resolve_symbol(g_pad_module, "scePadReadState", (void **)&pad_read_state) != 0 ||
        resolve_symbol(g_pad_module, "scePadClose", (void **)&pad_close) != 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: controller API unavailable");
        if (user_service_initialized && user_terminate)
            user_terminate();
        return NULL;
    }

    /* In a game process the pad service may already be initialized. */
    (void)pad_init();
    g_pad_handle = pad_open(user_id, ORBIS_PAD_PORT_TYPE_STANDARD, 0, NULL);
    if (g_pad_handle < 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: could not open controller 1");
        if (user_service_initialized && user_terminate)
            user_terminate();
        return NULL;
    }

    NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: controller input monitor ready");

    while (!__atomic_load_n(&g_stop_requested, __ATOMIC_ACQUIRE)) {
        uint32_t buttons = 0;
        if (pad_read_state(g_pad_handle, &state) == 0 && state.connected)
            buttons = state.buttons;
        /* No consume mask is applied: there is no verified GTA input hook yet. */
        (void)arab_cars_menu_input_update(buttons);
        sceKernelUsleep(50000);
    }

    if (g_pad_handle >= 0 && pad_close)
        pad_close(g_pad_handle);
    g_pad_handle = -1;

    if (user_service_initialized && user_terminate)
        user_terminate();

    return NULL;
}

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    __atomic_store_n(&g_stop_requested, 0, __ATOMIC_RELEASE);
    g_thread_started = 0;

    final_printf("[ARAB CARS SPAWNER] GoldHEN plugin_load reached.\\n");

    struct proc_info proc;
    memset(&proc, 0, sizeof(proc));
    if (sys_sdk_proc_info(&proc) != 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: cannot verify running title; plugin left inactive");
        final_printf("[ARAB CARS SPAWNER] process metadata unavailable; refusing to hook.\\n");
        return 0;
    }

    final_printf("[ARAB CARS SPAWNER] Process title=%s version=%s name=%s\\n",
        proc.titleid, proc.version, proc.name);

    if (strcmp(proc.titleid, "CUSA00419") != 0 ||
        strcmp(proc.version, "01.57") != 0) {
        NotifyStatic(TEX_ICON_SYSTEM,
            "ARAB CARS: target mismatch. Requires GTA V CUSA00419 01.57.");
        final_printf("[ARAB CARS SPAWNER] target mismatch; hook not installed.\\n");
        return 0;
    }

    if (arab_cars_menu_initialize(
            ORBIS_PAD_BUTTON_TRIANGLE, ORBIS_PAD_BUTTON_SQUARE,
            ORBIS_PAD_BUTTON_UP, ORBIS_PAD_BUTTON_DOWN,
            ORBIS_PAD_BUTTON_CROSS, ORBIS_PAD_BUTTON_CIRCLE) != 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: menu runtime initialization failed");
        final_printf("[ARAB CARS SPAWNER] menu runtime initialization failed.\n");
        return 0;
    }

    __atomic_store_n(&g_first_frame_logged, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&g_flip_log_count, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&g_video_register_log_count, 0, __ATOMIC_RELEASE);
    HOOK32(sceVideoOutRegisterBuffers);
    g_video_out_hook_installed = 1;
    HOOK32(sceGnmSubmitAndFlipCommandBuffers);
    g_frame_hook_installed = 1;
    NotifyStatic(TEX_ICON_SYSTEM,
        "ARAB CARS: CUSA00419 01.57 detected; diagnostic frame hook installed.");

    int32_t result = scePthreadCreate(&g_input_thread, NULL, input_worker, NULL,
        "arab_cars_input");
    if (result != 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "ARAB CARS: failed to start controller monitor");
        final_printf("[ARAB CARS SPAWNER] scePthreadCreate failed: %d\n", result);
        if (g_frame_hook_installed) {
            UNHOOK(sceGnmSubmitAndFlipCommandBuffers);
            g_frame_hook_installed = 0;
        }
        if (g_video_out_hook_installed) {
            UNHOOK(sceVideoOutRegisterBuffers);
            g_video_out_hook_installed = 0;
        }
        arab_cars_menu_shutdown();
        return 0;
    }

    g_thread_started = 1;
    NotifyStatic(TEX_ICON_SYSTEM,
        "ARAB CARS: menu input state connected. No overlay or car spawning yet.");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    __atomic_store_n(&g_stop_requested, 1, __ATOMIC_RELEASE);
    if (g_frame_hook_installed) {
        UNHOOK(sceGnmSubmitAndFlipCommandBuffers);
        g_frame_hook_installed = 0;
    }
    if (g_video_out_hook_installed) {
        UNHOOK(sceVideoOutRegisterBuffers);
        g_video_out_hook_installed = 0;
    }
    if (g_thread_started) {
        scePthreadJoin(g_input_thread, NULL);
        g_thread_started = 0;
    }
    arab_cars_menu_shutdown();

    final_printf("[ARAB CARS SPAWNER] GoldHEN plugin_unload reached.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}
