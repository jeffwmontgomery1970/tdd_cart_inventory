#include "inventory.hpp"

void Inventory::addProduct(const std::string& name, double price, int stock) {
    int idx = findProduct(name);
    if (idx >= 0) {
        products_[idx].stock += stock;
    } else {
        products_.push_back({name, price, stock});
    }
}

bool Inventory::removeProduct(const std::string& name) {
    int idx = findProduct(name);
    if (idx < 0) return false;
    products_.erase(products_.begin() + idx);
    return true;
}

bool Inventory::restock(const std::string& name, int quantity) {
    int idx = findProduct(name);
    if (idx < 0) return false;
    products_[idx].stock += quantity;
    return true;
}

bool Inventory::destock(const std::string& name, int quantity) {
    int idx = findProduct(name);
    if (idx < 0) return false;
    if (products_[idx].stock < quantity) return false;
    products_[idx].stock -= quantity;
    return true;
}

bool Inventory::isInStock(const std::string& name) const {
    int idx = findProduct(name);
    if (idx < 0) return false;
    return products_[idx].stock > 0;
}

int Inventory::getStock(const std::string& name) const {
    int idx = findProduct(name);
    if (idx < 0) return -1;
    return products_[idx].stock;
}

int Inventory::getProductCount() const {
    return static_cast<int>(products_.size());
}

const std::vector<InventoryItem>& Inventory::getProducts() const {
    return products_;
}

int Inventory::findProduct(const std::string& name) const {
    for (int i = 0; i < static_cast<int>(products_.size()); ++i) {
        if (products_[i].name == name) return i;
    }
    return -1;
}
