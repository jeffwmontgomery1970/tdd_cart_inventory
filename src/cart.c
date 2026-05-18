#include "cart.h"
#include <stdlib.h>

struct cart {
    double total;
};

cart_t* cart_create(void)
{
    return NULL;
}

void cart_destroy(cart_t* cart)
{
    (void)cart;
}

void cart_add_item(cart_t* cart, double price)
{
    (void)cart;
    (void)price;
}

double cart_get_total(const cart_t* cart)
{
    (void)cart;
    return -1.0;
}
