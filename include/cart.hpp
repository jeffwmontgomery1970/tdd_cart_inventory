#ifndef CART_HPP
#define CART_HPP

#include <string>
#include <vector>

struct CartItem {
    std::string name;
    double      price;
    int         quantity;
};

class Cart {
public:
    Cart() = default;
    ~Cart() = default;

    void   addItem(const std::string& name, double price, int quantity);
    bool   removeItem(const std::string& name);
    bool   updateQuantity(const std::string& name, int quantity);

    double getTotal() const;
    int    getItemCount() const;
    bool   isEmpty() const;

    const std::vector<CartItem>& getItems() const;

private:
    std::vector<CartItem> items_;

    int findItem(const std::string& name) const;
};

#endif
