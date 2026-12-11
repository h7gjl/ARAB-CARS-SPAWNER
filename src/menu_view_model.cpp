#include "menu_view_model.h"

#include <algorithm>

namespace arab_cars {

MenuViewSnapshot build_menu_view(
    const MenuModel& model,
    const std::string& title,
    std::size_t max_visible_rows) {
    MenuViewSnapshot snapshot;
    snapshot.title = title;
    snapshot.total_items = model.items().size();
    snapshot.has_items = !model.items().empty();
    snapshot.selected_index = snapshot.has_items ? model.selected_index() : 0;

    if (!snapshot.has_items || max_visible_rows == 0)
        return snapshot;

    const std::size_t count = model.items().size();
    const std::size_t visible = std::min(max_visible_rows, count);
    const std::size_t half = visible / 2;

    if (snapshot.selected_index > half)
        snapshot.first_visible_index = snapshot.selected_index - half;

    if (snapshot.first_visible_index + visible > count)
        snapshot.first_visible_index = count - visible;

    const std::size_t end = snapshot.first_visible_index + visible;
    snapshot.rows.reserve(visible);
    for (std::size_t i = snapshot.first_visible_index; i < end; ++i) {
        const auto& item = model.items()[i];
        snapshot.rows.push_back({item.id, item.label, i == snapshot.selected_index});
    }

    return snapshot;
}

} // namespace arab_cars
