#include <stdint.h>
#include "plugin_common.h"

attr_public const char *g_pluginName = "arab_cars_spawner";
attr_public const char *g_pluginDesc = "Arabic vehicle menu bootstrap for GTA V Story Mode";
attr_public const char *g_pluginAuth = "Noor Al-Din Ahmad Al-Salayta";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    final_printf("[ARAB CARS SPAWNER] GoldHEN plugin_load reached.\n");
    final_printf("[ARAB CARS SPAWNER] Target title: CUSA00419.\n");
    NotifyStatic(TEX_ICON_SYSTEM,
        "ARAB CARS SPAWNER loaded. This is a bootstrap build; overlay and vehicle spawning are not implemented yet.");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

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
