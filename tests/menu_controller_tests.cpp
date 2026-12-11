#include "menu_controller.h"

#include <cassert>
#include <iostream>

int main() {
    using namespace arab_cars;

    MenuModel model;
    model.set_items({
        {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300"},
        {"nissan_patrol", "نيسان باترول"},
        {"toyota_hilux", "تويوتا هايلكس"},
        {"mercedes_g63", "مرسيدس G63"}
    });
    MenuController controller(model);

    assert(!controller.is_open());
    assert(!controller.process({GameCommandType::NavigateDown, 0}));
    assert(!controller.process({GameCommandType::Confirm, 0}));

    assert(controller.process({GameCommandType::ToggleMenu, 0}));
    assert(controller.is_open());
    assert(controller.process({GameCommandType::NavigateDown, 0}));
    assert(model.selected_item()->id == "nissan_patrol");
    assert(controller.process({GameCommandType::NavigateUp, 0}));
    assert(model.selected_item()->id == "toyota_land_cruiser_300");

    assert(controller.process({GameCommandType::Confirm, 0}));
    assert(controller.last_confirmed_id() == "toyota_land_cruiser_300");
    assert(controller.process({GameCommandType::Back, 0}));
    assert(controller.is_open());
    assert(controller.last_confirmed_id().empty());

    assert(controller.process({GameCommandType::Back, 0}));
    assert(!controller.is_open());
    assert(!controller.process({GameCommandType::Back, 0}));

    model.set_items({});
    assert(controller.process({GameCommandType::ToggleMenu, 0}));
    assert(!controller.process({GameCommandType::Confirm, 0}));
    assert(controller.process({GameCommandType::ToggleMenu, 0}));

    std::cout << "Menu controller tests passed.\n";
    return 0;
}
