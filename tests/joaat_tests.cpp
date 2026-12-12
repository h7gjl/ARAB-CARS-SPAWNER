#include "check.h"
#include "joaat.h"
#include <iostream>

int main() {
    using arab_cars::joaat;
    CHECK(joaat("") == 0u);
    CHECK(joaat("adder") == 0xB779A091u);
    CHECK(joaat("ADDER") == joaat("adder"));
    static_assert(joaat("a") == 0xCA2E9442u, "known single-char vector");
    std::cout << "joaat tests passed.\n";
}
