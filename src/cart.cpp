#include "cart.hpp"
#include <algorithm>
#include <cmath>

void Cart::addItem(const std::string& name, double price, int quantity) {
    int idx = findItem(name);
    if (idx >= 0) {
        items_[idx].quantity += quantity;
    } else {
        items_.push_back({name, price, quantity});
    }
}

bool Cart::removeItem(const std::string& name) {
    int idx = findItem(name);
    if (idx < 0) return false;
    items_.erase(items_.begin() + idx);
    return true;
}

bool Cart::updateQuantity(const std::string& name, int quantity) {
    int idx = findItem(name);
    if (idx < 0) return false;
    if (quantity <= 0) {
        items_.erase(items_.begin() + idx);
    } else {
        items_[idx].quantity = quantity;
    }
    return true;
}

double Cart::getTotal() const {
    double subtotal = 0.0;
    for (const auto& item : items_) {
        subtotal += item.price * item.quantity;
    }
    if (subtotal >= 100.0) {
        subtotal *= 0.9;
    }
    return subtotal;
}

int Cart::getItemCount() const {
    return static_cast<int>(items_.size());
}

bool Cart::isEmpty() const {
    return items_.empty();
}

const std::vector<CartItem>& Cart::getItems() const {
    return items_;
}

int Cart::findItem(const std::string& name) const {
    for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
        if (items_[i].name == name) return i;
    }
    return -1;
}
