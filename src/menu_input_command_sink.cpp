#include "menu_input_command_sink.h"

namespace arab_cars {

void MenuInputCommandSink::enqueue(GameCommandType type) noexcept {
    if (!queue_.try_push({type, 0})) {
        dropped_commands_.fetch_add(1, std::memory_order_relaxed);
    }
}

void MenuInputCommandSink::on_open() {
    enqueue(GameCommandType::ToggleMenu);
}

void MenuInputCommandSink::on_close() {
    enqueue(GameCommandType::ToggleMenu);
}

void MenuInputCommandSink::on_next() {
    enqueue(GameCommandType::NavigateDown);
}

void MenuInputCommandSink::on_previous() {
    enqueue(GameCommandType::NavigateUp);
}

void MenuInputCommandSink::on_select() {
    enqueue(GameCommandType::Confirm);
}

void MenuInputCommandSink::on_back() {
    enqueue(GameCommandType::Back);
}

} // namespace arab_cars
