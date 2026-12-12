#include "menu_model.h"
#include <algorithm>

namespace arab_cars {
void MenuModel::set_items(const std::vector<MenuItem>& items) {
    items_ = items;
    if (items_.empty()) selected_index_ = 0;
    else if (selected_index_ >= items_.size()) selected_index_ = 0;
}
const std::vector<MenuItem>& MenuModel::items() const { return items_; }
void MenuModel::set_selected_index(unsigned int index) {
    if (!items_.empty() && index < items_.size()) selected_index_ = index;
}
unsigned int MenuModel::selected_index() const { return selected_index_; }
void MenuModel::move_next() {
    if (items_.empty()) return;
    selected_index_ = (selected_index_ + 1) % static_cast<unsigned int>(items_.size());
}
void MenuModel::move_prev() {
    if (items_.empty()) return;
    const unsigned int n = static_cast<unsigned int>(items_.size());
    selected_index_ = (selected_index_ + n - 1) % n;
}
}
