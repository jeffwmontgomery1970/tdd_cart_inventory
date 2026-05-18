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

int cart_add_inventory_item(cart_t* cart, inventory_item_t* item, int quantity)
{
    if (item->stock < quantity) {
        return -1;
    }
    item->stock -= quantity;
    cart->total += item->price * quantity;
    return 0;
}

double cart_get_total(const cart_t* cart)
{
    if (cart->total > DISCOUNT_THRESHOLD) {
        return cart->total * DISCOUNT_RATE;
    }
    return cart->total;
}
