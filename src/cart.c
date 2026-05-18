#include "cart.h"
#include <stdlib.h>

struct cart {
    double total;
};

cart_t* cart_create(void)
{
    cart_t* cart = malloc(sizeof(cart_t));
    if (cart) {
        cart->total = 0.0;
    }
    return cart;
}

void cart_destroy(cart_t* cart)
{
    free(cart);
}

void cart_add_item(cart_t* cart, double price)
{
    cart->total += price;
}

double cart_get_total(const cart_t* cart)
{
    double total = cart->total;
    if (total > 99.99) {
        total *= 0.9;
    }
    return total;
}
