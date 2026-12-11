#include "arabcars/input/menu_command.h"
#include "arabcars/input/menu_input_mapper.h"
#include "menu_controller.h"
#include "menu_input_command_sink.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

namespace {

using namespace arab_cars;
using namespace arab_cars::input;

constexpr std::uint32_t T = 1u << 0;
constexpr std::uint32_t S = 1u << 1;
constexpr std::uint32_t U = 1u << 2;
constexpr std::uint32_t D = 1u << 3;
constexpr std::uint32_t X = 1u << 4;
constexpr std::uint32_t O = 1u << 5;

struct RecordingSink final : MenuSink {
    std::vector<MenuCommand> events;
    void on_open() override { events.push_back(MenuCommand::Open); }
    void on_close() override { events.push_back(MenuCommand::Close); }
    void on_next() override { events.push_back(MenuCommand::Next); }
    void on_previous() override { events.push_back(MenuCommand::Previous); }
    void on_select() override { events.push_back(MenuCommand::Select); }
    void on_back() override { events.push_back(MenuCommand::Back); }
};

PadMasks masks() {
    PadMasks value;
    value.triangle = T;
    value.square = S;
    value.up = U;
    value.down = D;
    value.cross = X;
    value.circle = O;
    return value;
}

MapperConfig config(std::uint32_t chord_hold = 1) {
    MapperConfig value;
    value.chord_hold_samples = chord_hold;
    value.repeat_delay_samples = 3;
    value.repeat_interval_samples = 2;
    return value;
}

void open_menu(MenuInputMapper& mapper) {
    mapper.update(T | S);
    mapper.update(0);
}

void test_mapper_edges_and_toggle() {
    RecordingSink sink;
    MenuInputMapper mapper(masks(), sink, config());
    assert(mapper.update(T) == 0);
    assert(!mapper.is_open());
    const auto consumed = mapper.update(T | S);
    assert(mapper.is_open());
    assert((consumed & (T | S | U | D | X | O)) ==
           (T | S | U | D | X | O));
    mapper.update(T | S);
    mapper.update(0);
    mapper.update(S);
    mapper.update(S | T);
    assert(!mapper.is_open());
    assert(sink.events.size() == 2);
    assert(sink.events[0] == MenuCommand::Open);
    assert(sink.events[1] == MenuCommand::Close);
}

void test_hold_threshold() {
    RecordingSink sink;
    MenuInputMapper mapper(masks(), sink, config(3));
    mapper.update(T | S);
    mapper.update(T | S);
    assert(!mapper.is_open());
    mapper.update(T | S);
    assert(mapper.is_open());
}

void test_navigation_repeat_and_cancel() {
    RecordingSink sink;
    MenuInputMapper mapper(masks(), sink, config());
    open_menu(mapper);
    sink.events.clear();

    mapper.update(D);
    for (int i = 0; i < 5; ++i) mapper.update(D);
    assert(sink.events.size() == 3);
    assert(sink.events[0] == MenuCommand::Next);
    assert(sink.events[1] == MenuCommand::Next);
    assert(sink.events[2] == MenuCommand::Next);

    mapper.update(0);
    sink.events.clear();
    mapper.update(U | D);
    assert(sink.events.empty());
    mapper.update(U);
    assert(sink.events.size() == 1);
    assert(sink.events[0] == MenuCommand::Previous);
}

void test_select_and_back_are_edges() {
    RecordingSink sink;
    MenuInputMapper mapper(masks(), sink, config());
    open_menu(mapper);
    sink.events.clear();

    mapper.update(X);
    mapper.update(X);
    mapper.update(X);
    mapper.update(0);
    mapper.update(O);
    mapper.update(O);
    assert(sink.events.size() == 2);
    assert(sink.events[0] == MenuCommand::Select);
    assert(sink.events[1] == MenuCommand::Back);
}

void test_queue_adapter_drives_real_menu_controller() {
    MenuModel model;
    model.set_items({
        {"toyota_land_cruiser_300", "تويوتا لاندكروزر 300"},
        {"nissan_patrol", "نيسان باترول"},
        {"toyota_hilux", "تويوتا هايلكس"},
        {"mercedes_g63", "مرسيدس G63"}
    });
    MenuController controller(model);
    GameCommandQueue<64> queue;
    MenuInputCommandSink adapter(queue);
    MenuInputMapper mapper(masks(), adapter, config());

    // Input side is the only producer. This test is the game-thread consumer.
    mapper.update(T | S);
    GameCommand command{};
    while (queue.try_pop(command)) controller.process(command);
    assert(controller.is_open());

    mapper.update(0);
    mapper.update(D);
    while (queue.try_pop(command)) controller.process(command);
    assert(model.selected_item()->id == "nissan_patrol");

    mapper.update(0);
    mapper.update(X);
    while (queue.try_pop(command)) controller.process(command);
    assert(controller.last_confirmed_id() == "nissan_patrol");

    mapper.update(0);
    mapper.update(O);
    while (queue.try_pop(command)) controller.process(command);
    assert(controller.is_open());
    assert(controller.last_confirmed_id().empty());

    mapper.update(0);
    mapper.update(O);
    while (queue.try_pop(command)) controller.process(command);
    assert(!controller.is_open());
    assert(adapter.dropped_commands() == 0);
}

} // namespace

int main() {
    test_mapper_edges_and_toggle();
    test_hold_threshold();
    test_navigation_repeat_and_cancel();
    test_select_and_back_are_edges();
    test_queue_adapter_drives_real_menu_controller();
    std::cout << "Menu input mapper tests passed.\n";
    return 0;
}
