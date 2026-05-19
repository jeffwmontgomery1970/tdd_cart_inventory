#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <string>
#include <vector>

struct InventoryItem {
    std::string name;
    double      price;
    int         stock;
};

class Inventory {
public:
    Inventory() = default;
    ~Inventory() = default;

    void addProduct(const std::string& name, double price, int stock);
    bool removeProduct(const std::string& name);
    bool restock(const std::string& name, int quantity);
    bool destock(const std::string& name, int quantity);

    bool isInStock(const std::string& name) const;
    int  getStock(const std::string& name) const;
    int  getProductCount() const;

    const std::vector<InventoryItem>& getProducts() const;

private:
    std::vector<InventoryItem> products_;

    int findProduct(const std::string& name) const;
};

#endif
