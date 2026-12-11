#include "menu_model.h"

namespace arab_cars {
void MenuModel::set_items(const std::vector<MenuItem>& items) {
    items_ = items;
    if (items_.empty() || selected_index_ >= items_.size()) selected_index_ = 0;
}

const std::vector<MenuItem>& MenuModel::items() const {
    return items_;
}

void MenuModel::set_selected_index(unsigned int index) {
    if (!items_.empty() && index < items_.size()) selected_index_ = index;
}

unsigned int MenuModel::selected_index() const {
    return selected_index_;
}

bool MenuModel::move_selection(int direction) {
    if (items_.empty() || direction == 0) return false;
    const auto count = static_cast<unsigned int>(items_.size());
    if (direction > 0) selected_index_ = (selected_index_ + 1U) % count;
    else selected_index_ = (selected_index_ == 0U) ? count - 1U : selected_index_ - 1U;
    return true;
}

const MenuItem* MenuModel::selected_item() const {
    if (items_.empty() || selected_index_ >= items_.size()) return nullptr;
    return &items_[selected_index_];
}
}
