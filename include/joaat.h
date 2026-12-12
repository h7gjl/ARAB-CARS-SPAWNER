#pragma once
#include <cstdint>

namespace arab_cars {

// Jenkins one-at-a-time hash over ASCII-lowercased input.
// This computes a hash only; target-game compatibility still needs device
// verification against the exact GTA V build and call site.
constexpr std::uint32_t joaat(const char* s) {
    std::uint32_t h = 0;
    for (; *s; ++s) {
        char c = *s;
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        h += static_cast<std::uint8_t>(c);
        h += (h << 10);
        h ^= (h >> 6);
    }
    h += (h << 3);
    h ^= (h >> 11);
    h += (h << 15);
    return h;
}

}  // namespace arab_cars
