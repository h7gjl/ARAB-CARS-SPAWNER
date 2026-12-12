#pragma once
#include <string>
#include <vector>

namespace arab_cars {
struct MenuItem {
    std::string id;
    std::string label;
};

class MenuModel {
public:
    void set_items(const std::vector<MenuItem>& items);
    const std::vector<MenuItem>& items() const;
    void set_selected_index(unsigned int index);
    unsigned int selected_index() const;
    void move_next();  // wraps around; no-op when empty
    void move_prev();  // wraps around; no-op when empty
private:
    std::vector<MenuItem> items_;
    unsigned int selected_index_ = 0;
};
}
