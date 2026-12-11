#include "menu_runtime_bridge.h"
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
namespace {
constexpr std::uint32_t T=1u<<0, S=1u<<1, U=1u<<2, D=1u<<3, X=1u<<4, O=1u<<5;
void tick(){ (void)arab_cars_menu_frame_tick(); }
}
int main() {
    assert(arab_cars_menu_get_view(nullptr)==-1);
    assert(arab_cars_menu_initialize(T,S,U,D,X,O)==0);
    ArabCarsMenuView view{};
    assert(arab_cars_menu_get_view(&view)==0);
    assert(view.is_open==0 && view.has_items==1 && view.total_items==4 && view.row_count==4);
    assert(std::strcmp(view.rows[0].id,"toyota_land_cruiser_300")==0);
    assert(std::strcmp(view.rows[1].id,"nissan_patrol")==0);
    assert(std::strcmp(view.rows[2].id,"toyota_hilux")==0);
    assert(std::strcmp(view.rows[3].id,"mercedes_g63")==0);
    (void)arab_cars_menu_input_update(T|S); tick();
    assert(arab_cars_menu_get_view(&view)==0 && view.is_open==1);
    (void)arab_cars_menu_input_update(0); (void)arab_cars_menu_input_update(D); tick();
    assert(arab_cars_menu_get_view(&view)==0 && view.selected_index==1 && view.rows[1].selected==1);
    (void)arab_cars_menu_input_update(0); (void)arab_cars_menu_input_update(X); tick();
    (void)arab_cars_menu_input_update(0); (void)arab_cars_menu_input_update(O); tick();
    assert(arab_cars_menu_get_view(&view)==0 && view.is_open==1);
    (void)arab_cars_menu_input_update(0); (void)arab_cars_menu_input_update(O); tick();
    assert(arab_cars_menu_get_view(&view)==0 && view.is_open==0);
    arab_cars_menu_shutdown();
    assert(arab_cars_menu_get_view(&view)==-1);
    std::cout<<"Menu runtime bridge tests passed.\n";
}
