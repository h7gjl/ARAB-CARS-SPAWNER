#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define ARAB_CARS_MENU_MAX_ROWS 4
#define ARAB_CARS_MENU_ID_CAPACITY 64
#define ARAB_CARS_MENU_LABEL_CAPACITY 128
#define ARAB_CARS_MENU_TITLE_CAPACITY 64
typedef struct ArabCarsMenuRow { char id[ARAB_CARS_MENU_ID_CAPACITY]; char label[ARAB_CARS_MENU_LABEL_CAPACITY]; uint8_t selected; } ArabCarsMenuRow;
typedef struct ArabCarsMenuView {
    uint8_t is_open, has_items;
    uint32_t selected_index, first_visible_index, total_items, row_count;
    char title[ARAB_CARS_MENU_TITLE_CAPACITY];
    ArabCarsMenuRow rows[ARAB_CARS_MENU_MAX_ROWS];
} ArabCarsMenuView;
enum ArabCarsMenuFrameEvent {
    ARAB_CARS_MENU_EVENT_NONE = 0,
    ARAB_CARS_MENU_EVENT_OPEN_STATE_CHANGED = 1u << 0,
    ARAB_CARS_MENU_EVENT_SELECTION_CHANGED = 1u << 1,
    ARAB_CARS_MENU_EVENT_CONFIRMATION_CHANGED = 1u << 2
};
int arab_cars_menu_initialize(uint32_t triangle, uint32_t square, uint32_t up, uint32_t down, uint32_t cross, uint32_t circle);
uint32_t arab_cars_menu_input_update(uint32_t buttons);
uint32_t arab_cars_menu_frame_tick(void);
int arab_cars_menu_get_view(ArabCarsMenuView *out_view);
void arab_cars_menu_shutdown(void);
#ifdef __cplusplus
}
#endif
