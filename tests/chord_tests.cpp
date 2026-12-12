#include "input_chord.h"
#include "menu_model.h"
#include "check.h"
#include <iostream>

int main() {
    using namespace arab_cars;
    const std::uint32_t chord = kBtnTriangle | kBtnSquare;

    {
        ChordDetector d(chord, 300);
        CHECK(!d.update(kBtnTriangle, 0));
        CHECK(!d.update(chord, 10));
        CHECK(!d.update(chord, 309));
        CHECK(d.update(chord, 310));
        CHECK(!d.update(chord, 2000));
        CHECK(!d.update(0, 2010));
        CHECK(!d.update(chord, 2020));
        CHECK(d.update(chord, 2320));
    }
    {
        ChordDetector d(chord, 300);
        CHECK(!d.update(kBtnSquare, 0));
        CHECK(!d.update(kBtnSquare, 1000));
        CHECK(!d.update(chord, 1000));
        CHECK(!d.update(kBtnTriangle, 1200));
        CHECK(!d.update(chord, 1250));
        CHECK(!d.update(chord, 1549));
        CHECK(d.update(chord, 1550));
    }
    {
        ChordDetector d(chord, 0);
        CHECK(d.update(chord | kBtnCross, 5));
    }
    {
        ChordDetector d(0, 0);
        CHECK(!d.update(0xFFFFFFFFu, 1));
    }
    {
        MenuModel m;
        m.move_next();
        m.move_prev();
        CHECK(m.selected_index() == 0);
        m.set_items({{"a", "A"}, {"b", "B"}, {"c", "C"}});
        m.move_prev(); CHECK(m.selected_index() == 2);
        m.move_next(); CHECK(m.selected_index() == 0);
        m.move_next(); CHECK(m.selected_index() == 1);
    }
    std::cout << "Chord/menu tests passed.\n";
}
