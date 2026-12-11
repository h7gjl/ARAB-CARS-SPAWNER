#pragma once

#include "menu_model.h"

#include <cstddef>
#include <string>
#include <vector>

namespace arab_cars {

struct MenuViewRow {
    std::string id;
    std::string label;
    bool selected = false;
};

struct MenuViewSnapshot {
    std::string title;
    std::vector<MenuViewRow> rows;
    std::size_t selected_index = 0;
    std::size_t first_visible_index = 0;
    std::size_t total_items = 0;
    bool has_items = false;
};

// Produces a stable compact-menu snapshot for a future renderer.
// It does not draw pixels or access PS4 graphics APIs.
MenuViewSnapshot build_menu_view(
    const MenuModel& model,
    const std::string& title,
    std::size_t max_visible_rows);

} // namespace arab_cars
