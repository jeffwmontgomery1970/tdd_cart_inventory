#ifndef CART_H
#define CART_H

typedef struct cart cart_t;

typedef struct {
    double price;
    int stock;
} inventory_item_t;

cart_t* cart_create(void);
void cart_destroy(cart_t* cart);
void cart_add_item(cart_t* cart, double price);
int cart_add_inventory_item(cart_t* cart, inventory_item_t* item, int quantity);
double cart_get_total(const cart_t* cart);

#endif
