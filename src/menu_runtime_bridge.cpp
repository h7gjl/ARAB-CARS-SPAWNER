#include "menu_runtime_bridge.h"
#include "arabcars/input/menu_input_mapper.h"
#include "game_command_queue.h"
#include "menu_controller.h"
#include "menu_input_command_sink.h"
#include "menu_model.h"
#include "menu_view_model.h"
#include <atomic>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
namespace {
class MenuRuntime {
public:
    explicit MenuRuntime(const arab_cars::input::PadMasks& masks)
        : sink_(queue_), controller_(model_), mapper_(masks, sink_) {
        model_.set_items({
            {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300"},
            {"nissan_patrol", "نيسان باترول"},
            {"toyota_hilux", "تويوتا هايلكس"},
            {"mercedes_g63", "مرسيدس G63"}
        });
    }
    std::uint32_t input_update(std::uint32_t buttons) { return mapper_.update(buttons); }
    std::uint32_t frame_tick() {
        if (consumer_lock_.test_and_set(std::memory_order_acquire)) return ARAB_CARS_MENU_EVENT_NONE;
        const bool was_open = controller_.is_open();
        const unsigned int old_selection = model_.selected_index();
        const std::string old_confirmation = controller_.last_confirmed_id();
        arab_cars::GameCommand command{};
        while (queue_.try_pop(command)) controller_.process(command);
        std::uint32_t events = ARAB_CARS_MENU_EVENT_NONE;
        if (was_open != controller_.is_open()) events |= ARAB_CARS_MENU_EVENT_OPEN_STATE_CHANGED;
        if (old_selection != model_.selected_index()) events |= ARAB_CARS_MENU_EVENT_SELECTION_CHANGED;
        if (old_confirmation != controller_.last_confirmed_id()) events |= ARAB_CARS_MENU_EVENT_CONFIRMATION_CHANGED;
        consumer_lock_.clear(std::memory_order_release);
        return events;
    }
    bool get_view(ArabCarsMenuView& out) const {
        std::memset(&out, 0, sizeof(out));
        const auto snapshot = arab_cars::build_menu_view(model_, "قائمة السيارات", ARAB_CARS_MENU_MAX_ROWS);
        out.is_open = controller_.is_open() ? 1 : 0;
        out.has_items = snapshot.has_items ? 1 : 0;
        out.selected_index = static_cast<std::uint32_t>(snapshot.selected_index);
        out.first_visible_index = static_cast<std::uint32_t>(snapshot.first_visible_index);
        out.total_items = static_cast<std::uint32_t>(snapshot.total_items);
        copy_text(out.title, sizeof(out.title), snapshot.title);
        const std::size_t count = snapshot.rows.size() < ARAB_CARS_MENU_MAX_ROWS ? snapshot.rows.size() : ARAB_CARS_MENU_MAX_ROWS;
        out.row_count = static_cast<std::uint32_t>(count);
        for (std::size_t i = 0; i < count; ++i) {
            copy_text(out.rows[i].id, sizeof(out.rows[i].id), snapshot.rows[i].id);
            copy_text(out.rows[i].label, sizeof(out.rows[i].label), snapshot.rows[i].label);
            out.rows[i].selected = snapshot.rows[i].selected ? 1 : 0;
        }
        return true;
    }
private:
    static void copy_text(char* dst, std::size_t cap, const std::string& src) {
        if (!cap) return;
        std::strncpy(dst, src.c_str(), cap - 1);
        dst[cap - 1] = '\0';
    }
    arab_cars::GameCommandQueue<64> queue_;
    arab_cars::MenuInputCommandSink sink_;
    arab_cars::MenuModel model_;
    arab_cars::MenuController controller_;
    arab_cars::input::MenuInputMapper mapper_;
    std::atomic_flag consumer_lock_ = ATOMIC_FLAG_INIT;
};
MenuRuntime* g_runtime = nullptr;
}
extern "C" int arab_cars_menu_initialize(std::uint32_t triangle, std::uint32_t square,
    std::uint32_t up, std::uint32_t down, std::uint32_t cross, std::uint32_t circle) {
    if (g_runtime) return 0;
    arab_cars::input::PadMasks masks;
    masks.triangle = triangle; masks.square = square; masks.up = up; masks.down = down;
    masks.cross = cross; masks.circle = circle;
    g_runtime = new (std::nothrow) MenuRuntime(masks);
    return g_runtime ? 0 : -1;
}
extern "C" std::uint32_t arab_cars_menu_input_update(std::uint32_t buttons) {
    return g_runtime ? g_runtime->input_update(buttons) : 0;
}
extern "C" std::uint32_t arab_cars_menu_frame_tick(void) {
    return g_runtime ? g_runtime->frame_tick() : ARAB_CARS_MENU_EVENT_NONE;
}
extern "C" int arab_cars_menu_get_view(ArabCarsMenuView* out_view) {
    if (!g_runtime || !out_view) return -1;
    return g_runtime->get_view(*out_view) ? 0 : -1;
}
extern "C" void arab_cars_menu_shutdown(void) {
    delete g_runtime;
    g_runtime = nullptr;
}
