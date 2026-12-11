#include "menu_controller.h"

namespace arab_cars {

bool MenuController::process(const GameCommand& command) noexcept {
    switch (command.type) {
    case GameCommandType::ToggleMenu:
        open_ = !open_;
        return true;
    case GameCommandType::NavigateUp:
        return open_ && model_.move_selection(-1);
    case GameCommandType::NavigateDown:
        return open_ && model_.move_selection(1);
    case GameCommandType::Confirm: {
        if (!open_) return false;
        const auto* item = model_.selected_item();
        if (item == nullptr) return false;
        last_confirmed_id_ = item->id;
        return true;
    }
    case GameCommandType::Back:
        if (!open_) return false;
        if (!last_confirmed_id_.empty()) {
            last_confirmed_id_.clear();
            return true;
        }
        open_ = false;
        return true;
    }
    return false;
}

} // namespace arab_cars
