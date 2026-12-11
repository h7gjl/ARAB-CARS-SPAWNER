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
    bool move_selection(int direction);
    const MenuItem* selected_item() const;
private:
    std::vector<MenuItem> items_;
    unsigned int selected_index_ = 0;
};
}
