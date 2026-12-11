#include "menu_model.h"
#include "vehicle_catalog.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace arab_cars;

    MenuModel menu;
    assert(menu.items().empty());
    assert(menu.selected_index() == 0);

    menu.set_items({{"vehicles", "Vehicles"}, {"favorites", "Favorites"}});
    assert(menu.items().size() == 2);
    assert(menu.selected_index() == 0);

    menu.set_selected_index(1);
    assert(menu.selected_index() == 1);

    menu.set_selected_index(99);
    assert(menu.selected_index() == 1);

    menu.set_items({{"only", "Only"}});
    assert(menu.selected_index() == 0);

    menu.set_items({});
    assert(menu.items().empty());
    assert(menu.selected_index() == 0);

    VehicleCatalog catalog;
    catalog.set_vehicles({
        {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300", "Toyota", "SUV", ""}
    });
    assert(catalog.vehicles().size() == 1);
    assert(catalog.vehicles().front().id == "toyota_land_cruiser_300");

    std::cout << "Core tests passed.\n";
    return 0;
}
