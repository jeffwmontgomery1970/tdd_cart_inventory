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

TEST_LIST = {
    {"cart_empty_value", test_cart_empty_value},
    {"cart_value_increases_with_items", test_cart_value_increases_with_items},
    {"cart_discount_above_99_99", test_cart_discount_above_99_99},
    {NULL, NULL}
};
