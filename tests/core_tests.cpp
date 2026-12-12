#include "menu_model.h"
#include "vehicle_catalog.h"

#include "check.h"
#include <iostream>
#include <vector>

int main() {
    using namespace arab_cars;

    MenuModel menu;
    CHECK(menu.items().empty());
    CHECK(menu.selected_index() == 0);

    menu.set_items({{"vehicles", "Vehicles"}, {"favorites", "Favorites"}});
    CHECK(menu.items().size() == 2);
    CHECK(menu.selected_index() == 0);

    menu.set_selected_index(1);
    CHECK(menu.selected_index() == 1);

    menu.set_selected_index(99);
    CHECK(menu.selected_index() == 1);

    menu.set_items({{"only", "Only"}});
    CHECK(menu.selected_index() == 0);

    menu.set_items({});
    CHECK(menu.items().empty());
    CHECK(menu.selected_index() == 0);

    VehicleCatalog catalog;
    catalog.set_vehicles({
        {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300", "Toyota", "SUV", ""}
    });
    CHECK(catalog.vehicles().size() == 1);
    CHECK(catalog.vehicles().front().id == "toyota_land_cruiser_300");

    std::cout << "Core tests passed.\n";
    return 0;
}
