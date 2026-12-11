#include "menu_view_model.h"

#include <cassert>
#include <iostream>

int main() {
    using namespace arab_cars;
    MenuModel model;
    model.set_items({
        {"lc300", "تويوتا لاندكروزر 300"},
        {"patrol", "نيسان باترول"},
        {"hilux", "تويوتا هايلكس"},
        {"g63", "مرسيدس G63"},
        {"extra", "عنصر إضافي"}
    });

    auto view = build_menu_view(model, "سيارات مدار", 3);
    assert(view.title == "سيارات مدار");
    assert(view.total_items == 5);
    assert(view.has_items);
    assert(view.selected_index == 0);
    assert(view.first_visible_index == 0);
    assert(view.rows.size() == 3);
    assert(view.rows[0].id == "lc300" && view.rows[0].selected);
    assert(!view.rows[1].selected);

    model.set_selected_index(3);
    view = build_menu_view(model, "السيارات", 3);
    assert(view.first_visible_index == 2);
    assert(view.rows.size() == 3);
    assert(view.rows[0].id == "hilux" && !view.rows[0].selected);
    assert(view.rows[1].id == "g63" && view.rows[1].selected);
    assert(view.rows[2].id == "extra");

    view = build_menu_view(model, "السيارات", 0);
    assert(view.has_items && view.rows.empty());

    model.set_items({});
    view = build_menu_view(model, "السيارات", 4);
    assert(!view.has_items);
    assert(view.total_items == 0);
    assert(view.rows.empty());

    std::cout << "Menu view model tests passed.\n";
    return 0;
}
