#include <cstdio>
#include "cart.hpp"
#include "inventory.hpp"

int main() {
    std::printf("=== Cart & Inventory System ===\n\n");

    Inventory inv;
    inv.addProduct("Apple",  1.50, 100);
    inv.addProduct("Banana", 2.25,  80);
    inv.addProduct("Orange", 3.00,  60);

    std::printf("Inventory (%d products):\n", inv.getProductCount());
    for (const auto& p : inv.getProducts()) {
        std::printf("  %-12s  $%.2f  stock: %d\n",
                    p.name.c_str(), p.price, p.stock);
    }

    Cart cart;
    cart.addItem("Apple",  1.50, 10);
    cart.addItem("Banana", 2.25,  8);
    cart.addItem("Orange", 3.00, 12);

    std::printf("\nCart (%d items):\n", cart.getItemCount());
    for (const auto& item : cart.getItems()) {
        std::printf("  %-12s  $%.2f x %d\n",
                    item.name.c_str(), item.price, item.quantity);
    }
    std::printf("\nTotal: $%.2f\n", cart.getTotal());

    return 0;
}
