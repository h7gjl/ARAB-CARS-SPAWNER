#include "menu_model.h"
#include "vehicle_catalog.h"
#include "game_command_queue.h"

#include <cassert>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    using namespace arab_cars;

    MenuModel menu;
    assert(menu.items().empty());
    assert(menu.selected_index() == 0);
    assert(menu.selected_item() == nullptr);
    assert(!menu.move_selection(1));

    menu.set_items({{"vehicles", "المركبات"}, {"favorites", "المفضلة"}, {"settings", "الإعدادات"}});
    assert(menu.items().size() == 3);
    assert(menu.selected_index() == 0);
    assert(menu.selected_item() != nullptr);
    assert(menu.selected_item()->id == "vehicles");

    assert(menu.move_selection(1));
    assert(menu.selected_index() == 1);
    assert(menu.selected_item()->id == "favorites");
    assert(menu.move_selection(-1));
    assert(menu.selected_index() == 0);
    assert(menu.move_selection(-1));
    assert(menu.selected_index() == 2);
    assert(menu.move_selection(1));
    assert(menu.selected_index() == 0);
    assert(!menu.move_selection(0));

    menu.set_selected_index(1);
    assert(menu.selected_index() == 1);
    menu.set_selected_index(99);
    assert(menu.selected_index() == 1);

    menu.set_items({{"only", "واحد"}});
    assert(menu.selected_index() == 0);
    assert(menu.move_selection(1));
    assert(menu.selected_index() == 0);

    menu.set_items({});
    assert(menu.items().empty());
    assert(menu.selected_index() == 0);
    assert(menu.selected_item() == nullptr);
    assert(!menu.move_selection(-1));

    VehicleCatalog catalog;
    catalog.set_vehicles({
        {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300", "Toyota", "SUV", ""},
        {"nissan_patrol", "نيسان باترول", "Nissan", "SUV", ""},
        {"toyota_hilux", "تويوتا هايلكس", "Toyota", "Pickup", ""}
    });
    assert(catalog.vehicles().size() == 3);
    assert(catalog.vehicles().front().id == "toyota_land_cruiser_300");
    assert(catalog.find_by_id("nissan_patrol") != nullptr);
    assert(catalog.find_by_id("nissan_patrol")->name_ar == "نيسان باترول");
    assert(catalog.find_by_id("unknown") == nullptr);
    assert(catalog.by_category("SUV").size() == 2);
    assert(catalog.by_category("Pickup").size() == 1);
    assert(catalog.by_category("Unknown").empty());

    GameCommandQueue<4> queue;
    GameCommand command{};
    assert(queue.empty());
    assert(!queue.try_pop(command));
    assert(queue.try_push({GameCommandType::ToggleMenu, 0}));
    assert(queue.try_push({GameCommandType::NavigateDown, 1}));
    assert(queue.try_push({GameCommandType::Confirm, 0}));
    assert(!queue.try_push({GameCommandType::Back, 0}));
    assert(queue.try_pop(command) && command.type == GameCommandType::ToggleMenu);
    assert(queue.try_pop(command) && command.type == GameCommandType::NavigateDown && command.value == 1);
    assert(queue.try_push({GameCommandType::Back, 7}));
    assert(queue.try_pop(command) && command.type == GameCommandType::Confirm);
    assert(queue.try_pop(command) && command.type == GameCommandType::Back && command.value == 7);
    assert(queue.empty());
    assert(!queue.try_pop(command));

    std::cout << "Core tests passed.\n";
    return 0;
}
