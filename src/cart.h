#ifndef CART_H
#define CART_H

typedef struct cart cart_t;

cart_t* cart_create(void);
void cart_destroy(cart_t* cart);
void cart_add_item(cart_t* cart, double price);
double cart_get_total(const cart_t* cart);

#endif
