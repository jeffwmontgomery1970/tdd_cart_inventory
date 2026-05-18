#include "cart.h"
#include <stdlib.h>

#define DISCOUNT_THRESHOLD 99.99
#define DISCOUNT_RATE      0.9

struct cart {
    double total;
};

cart_t* cart_create(void)
{
    return calloc(1, sizeof(cart_t));
}

void cart_destroy(cart_t* cart)
{
    free(cart);
}

void cart_add_item(cart_t* cart, double price)
{
    cart->total += price;
}

int cart_add_inventory_item(cart_t* cart, inventory_item_t* item, int quantity)
{
    (void)cart;
    (void)item;
    (void)quantity;
    return -1;
}

double cart_get_total(const cart_t* cart)
{
    if (cart->total > DISCOUNT_THRESHOLD) {
        return cart->total * DISCOUNT_RATE;
    }
    return cart->total;
}
