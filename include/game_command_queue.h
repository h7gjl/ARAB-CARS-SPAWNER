#pragma once
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

namespace arab_cars {

// Fixed-size single-producer/single-consumer queue.
// Controller input produces commands; a future verified game-thread callback consumes them.
enum class GameCommandType : std::uint8_t { ToggleMenu, NavigateUp, NavigateDown, Confirm, Back };
struct GameCommand { GameCommandType type; std::uint32_t value = 0; };

template <std::size_t Capacity>
class GameCommandQueue {
    static_assert(Capacity >= 2, "Queue needs at least two slots");
public:
    static constexpr std::size_t usable_capacity = Capacity - 1;

    bool try_push(const GameCommand& command) noexcept {
        const auto head = head_.load(std::memory_order_relaxed);
        const auto next = increment(head);
        if (next == tail_.load(std::memory_order_acquire)) return false;
        slots_[head] = command;
        head_.store(next, std::memory_order_release);
        return true;
    }

    bool try_pop(GameCommand& command) noexcept {
        const auto tail = tail_.load(std::memory_order_relaxed);
        if (tail == head_.load(std::memory_order_acquire)) return false;
        command = slots_[tail];
        tail_.store(increment(tail), std::memory_order_release);
        return true;
    }

    bool empty() const noexcept {
        return tail_.load(std::memory_order_acquire) == head_.load(std::memory_order_acquire);
    }

private:
    static constexpr std::size_t increment(std::size_t i) noexcept { return (i + 1) % Capacity; }
    std::array<GameCommand, Capacity> slots_{};
    alignas(64) std::atomic<std::size_t> head_{0};
    alignas(64) std::atomic<std::size_t> tail_{0};
};
} // namespace arab_cars
