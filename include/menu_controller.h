#pragma once

#include "game_command_queue.h"
#include "menu_model.h"

#include <string>

namespace arab_cars {

// Portable menu state machine. It handles menu navigation only; it is not a
// PS4 renderer and does not call game natives or spawn vehicles.
class MenuController {
public:
    explicit MenuController(MenuModel& model) noexcept : model_(model) {}

    bool process(const GameCommand& command) noexcept;
    bool is_open() const noexcept { return open_; }
    const std::string& last_confirmed_id() const noexcept { return last_confirmed_id_; }
    void clear_confirmation() noexcept { last_confirmed_id_.clear(); }

private:
    MenuModel& model_;
    bool open_ = false;
    std::string last_confirmed_id_;
};

} // namespace arab_cars
