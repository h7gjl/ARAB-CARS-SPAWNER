#pragma once
#include <cstdint>

namespace arab_cars {

// Platform-neutral button bits. The PS4 adapter must translate the real pad
// bitmask into these using the SDK headers for the installed SDK.
enum ButtonBit : std::uint32_t {
    kBtnTriangle = 1u << 0,
    kBtnSquare   = 1u << 1,
    kBtnCross    = 1u << 2,
    kBtnCircle   = 1u << 3,
    kBtnUp       = 1u << 4,
    kBtnDown     = 1u << 5,
    kBtnLeft     = 1u << 6,
    kBtnRight    = 1u << 7,
};

// Fires once after the complete chord is held continuously for hold_ms.
// Re-arming requires at least one chord button to be released.
class ChordDetector {
public:
    ChordDetector(std::uint32_t chord, std::uint32_t hold_ms)
        : chord_(chord), hold_ms_(hold_ms) {}
    bool update(std::uint32_t buttons, std::uint64_t now_ms);
private:
    std::uint32_t chord_;
    std::uint32_t hold_ms_;
    bool holding_ = false;
    bool fired_ = false;
    std::uint64_t hold_start_ms_ = 0;
};

}  // namespace arab_cars
