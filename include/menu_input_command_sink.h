#pragma once

#include "arabcars/input/menu_sink.h"
#include "game_command_queue.h"

#include <atomic>
#include <cstdint>

namespace arab_cars {

// Adapter from semantic input events to the existing SPSC game-command queue.
// Construct/use this object on the single producer (input) thread. The game
// thread is the sole consumer and owns MenuController.
class MenuInputCommandSink final : public input::MenuSink {
public:
    explicit MenuInputCommandSink(GameCommandQueue<64>& queue) noexcept
        : queue_(queue) {}

    void on_open() override;
    void on_close() override;
    void on_next() override;
    void on_previous() override;
    void on_select() override;
    void on_back() override;

    std::uint32_t dropped_commands() const noexcept {
        return dropped_commands_.load(std::memory_order_relaxed);
    }

private:
    void enqueue(GameCommandType type) noexcept;

    GameCommandQueue<64>& queue_;
    std::atomic<std::uint32_t> dropped_commands_{0};
};

} // namespace arab_cars
