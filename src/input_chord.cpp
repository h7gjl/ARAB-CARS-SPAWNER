#include "input_chord.h"

namespace arab_cars {

bool ChordDetector::update(std::uint32_t buttons, std::uint64_t now_ms) {
    const bool all_down = chord_ != 0 && (buttons & chord_) == chord_;
    if (!all_down) {
        holding_ = false;
        fired_ = false;
        return false;
    }
    if (!holding_) {
        holding_ = true;
        hold_start_ms_ = now_ms;
    }
    if (!fired_ && now_ms - hold_start_ms_ >= hold_ms_) {
        fired_ = true;
        return true;
    }
    return false;
}

}  // namespace arab_cars
