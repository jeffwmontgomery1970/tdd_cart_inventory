#include "cart.h"
#include "acutest.h"

void test_cart_empty_value(void)
{
    cart_t* cart = cart_create();
    TEST_CHECK(cart_get_total(cart) == 0.0);
    cart_destroy(cart);
}

void test_cart_value_increases_with_items(void)
{
    cart_t* cart = cart_create();
    cart_add_item(cart, 10.0);
    cart_add_item(cart, 20.0);
    TEST_CHECK(cart_get_total(cart) == 30.0);
    cart_destroy(cart);
}

void test_cart_discount_above_99_99(void)
{
    cart_t* cart = cart_create();
    cart_add_item(cart, 50.0);
    cart_add_item(cart, 60.0);
    double total = cart_get_total(cart);
    TEST_CHECK(total == 99.0);
    cart_destroy(cart);
}

void test_cannot_add_out_of_stock_item(void)
{
    cart_t* cart = cart_create();
    inventory_item_t item = { .price = 10.0, .stock = 0 };
    int result = cart_add_inventory_item(cart, &item, 1);
    TEST_CHECK(result == -1);
    TEST_CHECK(cart_get_total(cart) == 0.0);
    cart_destroy(cart);
}

void test_cart_value_with_item_quantity(void)
{
    cart_t* cart = cart_create();
    inventory_item_t item = { .price = 5.0, .stock = 10 };
    cart_add_inventory_item(cart, &item, 3);
    TEST_CHECK(cart_get_total(cart) == 15.0);
    cart_destroy(cart);
}

void test_stock_decreases_when_added_to_cart(void)
{
    cart_t* cart = cart_create();
    inventory_item_t item = { .price = 5.0, .stock = 10 };
    cart_add_inventory_item(cart, &item, 3);
    TEST_CHECK(item.stock == 7);
    cart_destroy(cart);
}

TEST_LIST = {
    {"cart_empty_value", test_cart_empty_value},
    {"cart_value_increases_with_items", test_cart_value_increases_with_items},
    {"cart_discount_above_99_99", test_cart_discount_above_99_99},
    {"cannot_add_out_of_stock_item", test_cannot_add_out_of_stock_item},
    {"cart_value_with_item_quantity", test_cart_value_with_item_quantity},
    {"stock_decreases_when_added_to_cart", test_stock_decreases_when_added_to_cart},
    {NULL, NULL}
};
