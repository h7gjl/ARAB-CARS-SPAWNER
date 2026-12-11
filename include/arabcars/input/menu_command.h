#pragma once

#include <cstdint>

namespace arab_cars {
namespace input {

enum class MenuCommand : std::uint8_t {
    None,
    Open,
    Close,
    Next,
    Previous,
    Select,
    Back
};

} // namespace input
} // namespace arab_cars
