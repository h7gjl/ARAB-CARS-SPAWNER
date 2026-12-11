#pragma once

#include "arabcars/input/menu_sink.h"

#include <cstdint>

namespace arab_cars {
namespace input {

// Button masks are injected by the platform adapter. This keeps the mapper
// independent of Orbis/GoldHEN headers and makes its behavior host-testable.
struct PadMasks {
    std::uint32_t triangle = 0;
    std::uint32_t square = 0;
    std::uint32_t up = 0;
    std::uint32_t down = 0;
    std::uint32_t cross = 0;
    std::uint32_t circle = 0;
};

struct MapperConfig {
    std::uint32_t chord_hold_samples = 1;
    std::uint32_t repeat_delay_samples = 20;
    std::uint32_t repeat_interval_samples = 5;
};

class MenuInputMapper {
public:
    MenuInputMapper(const PadMasks& masks, MenuSink& sink,
                    MapperConfig config = MapperConfig()) noexcept
        : masks_(masks), sink_(sink), config_(config) {
        if (config_.chord_hold_samples == 0) config_.chord_hold_samples = 1;
        if (config_.repeat_interval_samples == 0) config_.repeat_interval_samples = 1;
    }

    bool is_open() const noexcept { return open_; }

    // Call once per controller sample. Returns a mask for a future, verified
    // game-input interception point. The current polling PRX does NOT apply it
    // to GTA's input and therefore does not block buttons in the game.
    std::uint32_t update(std::uint32_t buttons) {
        const std::uint32_t pressed = buttons & ~previous_buttons_;
        const std::uint32_t chord = masks_.triangle | masks_.square;
        const bool chord_down = chord != 0 && (buttons & chord) == chord;
        bool toggled = false;

        if (chord_down) {
            if (chord_samples_ != UINT32_MAX) ++chord_samples_;
        } else {
            chord_samples_ = 0;
            chord_latched_ = false;
        }

        if (chord_down && !chord_latched_ &&
            chord_samples_ >= config_.chord_hold_samples) {
            chord_latched_ = true;
            toggled = true;
            if (open_) {
                close();
            } else {
                open_ = true;
                has_confirmation_ = false;
                sink_.on_open();
                seed_repeat(buttons);
            }
        }

        std::uint32_t consumed = 0;
        if (chord_latched_) consumed |= chord;

        if (open_) {
            consumed |= chord | masks_.up | masks_.down |
                        masks_.cross | masks_.circle;
            if (!toggled) navigate(buttons, pressed);
        } else {
            last_direction_ = 0;
            held_samples_ = 0;
            suppress_direction_ = false;
        }

        previous_buttons_ = buttons;
        return consumed;
    }

private:
    int direction(std::uint32_t buttons) const noexcept {
        const bool up = (buttons & masks_.up) != 0;
        const bool down = (buttons & masks_.down) != 0;
        if (up == down) return 0;
        return up ? -1 : 1;
    }

    void seed_repeat(std::uint32_t buttons) noexcept {
        last_direction_ = direction(buttons);
        held_samples_ = 0;
        suppress_direction_ = last_direction_ != 0;
    }

    void navigate(std::uint32_t buttons, std::uint32_t pressed) {
        const int dir = direction(buttons);
        bool repeat = false;

        if (dir == 0) {
            last_direction_ = 0;
            held_samples_ = 0;
            suppress_direction_ = false;
        } else if (dir != last_direction_) {
            last_direction_ = dir;
            held_samples_ = 0;
            suppress_direction_ = false;
            repeat = true;
        } else if (!suppress_direction_) {
            if (held_samples_ != UINT32_MAX) ++held_samples_;
            if (held_samples_ >= config_.repeat_delay_samples &&
                ((held_samples_ - config_.repeat_delay_samples) %
                 config_.repeat_interval_samples) == 0) {
                repeat = true;
            }
        }

        if (repeat) {
            if (dir < 0) sink_.on_previous();
            else sink_.on_next();
        }

        if ((pressed & masks_.cross) != 0) {
            has_confirmation_ = true;
            sink_.on_select();
        }

        if ((pressed & masks_.circle) != 0) {
            // Match the current flat MenuController contract: Back first clears
            // a confirmed item; a subsequent Back closes the menu. There is no
            // nested submenu stack in MenuController today.
            sink_.on_back();
            if (has_confirmation_) {
                has_confirmation_ = false;
            } else {
                open_ = false;
                last_direction_ = 0;
                held_samples_ = 0;
                suppress_direction_ = false;
            }
        }
    }

    void close() {
        open_ = false;
        has_confirmation_ = false;
        sink_.on_close();
    }

    PadMasks masks_;
    MenuSink& sink_;
    MapperConfig config_;
    std::uint32_t previous_buttons_ = 0;
    std::uint32_t chord_samples_ = 0;
    std::uint32_t held_samples_ = 0;
    int last_direction_ = 0;
    bool chord_latched_ = false;
    bool suppress_direction_ = false;
    bool has_confirmation_ = false;
    bool open_ = false;
};

} // namespace input
} // namespace arab_cars
