#include "simple_test.h"
#include "cart.hpp"

TEST(EmptyCartHasZeroTotal) {
    Cart cart;
    ASSERT_DOUBLE_EQ(cart.getTotal(), 0.0);
}

TEST(EmptyCartHasZeroItemCount) {
    Cart cart;
    ASSERT_INT_EQ(cart.getItemCount(), 0);
    ASSERT_BOOL_TRUE(cart.isEmpty());
}

TEST(AddSingleItemUpdatesTotal) {
    Cart cart;
    cart.addItem("Widget", 10.0, 2);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 20.0);
    ASSERT_INT_EQ(cart.getItemCount(), 1);
}

TEST(AddMultipleItemsAccumulatesTotal) {
    Cart cart;
    cart.addItem("Item A", 10.0, 2);
    cart.addItem("Item B", 15.0, 3);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 65.0);
    ASSERT_INT_EQ(cart.getItemCount(), 2);
}

TEST(DiscountAppliedWhenTotalReachesOneHundred) {
    Cart cart;
    cart.addItem("Item A", 50.0, 1);
    cart.addItem("Item B", 50.0, 1);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 90.0);
}

TEST(NoDiscountJustUnderOneHundred) {
    Cart cart;
    cart.addItem("Item", 99.99, 1);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 99.99);
}

TEST(DiscountAppliedJustOverOneHundred) {
    Cart cart;
    cart.addItem("Item", 100.01, 1);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 90.009);
}

TEST(UpdateQuantityChangesTotal) {
    Cart cart;
    cart.addItem("Widget", 25.0, 2);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 50.0);
    cart.updateQuantity("Widget", 4);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 100.0 * 0.9);
}

TEST(UpdateQuantityToZeroRemovesItem) {
    Cart cart;
    cart.addItem("Product", 25.0, 3);
    cart.updateQuantity("Product", 0);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 0.0);
    ASSERT_INT_EQ(cart.getItemCount(), 0);
}

TEST(UpdateNonExistentItemReturnsFalse) {
    Cart cart;
    cart.addItem("Existing", 50.0, 1);
    bool result = cart.updateQuantity("Ghost", 5);
    ASSERT_BOOL_FALSE(result);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 50.0);
}

TEST(RemoveItemDecreasesTotal) {
    Cart cart;
    cart.addItem("Item A", 30.0, 2);
    cart.addItem("Item B", 35.0, 1);
    cart.removeItem("Item A");
    ASSERT_DOUBLE_EQ(cart.getTotal(), 35.0);
    ASSERT_INT_EQ(cart.getItemCount(), 1);
}

TEST(RemoveNonExistentItemReturnsFalse) {
    Cart cart;
    cart.addItem("Item", 50.0, 1);
    bool result = cart.removeItem("Ghost");
    ASSERT_BOOL_FALSE(result);
    ASSERT_INT_EQ(cart.getItemCount(), 1);
}

TEST(AddSameItemTwiceIncreasesQuantity) {
    Cart cart;
    cart.addItem("Widget", 10.0, 2);
    cart.addItem("Widget", 10.0, 3);
    ASSERT_INT_EQ(cart.getItemCount(), 1);
    ASSERT_DOUBLE_EQ(cart.getTotal(), 50.0);
}

int main() {
    std::printf("========== Running Cart Tests ==========\n\n");

    RUN_TEST(EmptyCartHasZeroTotal);
    RUN_TEST(EmptyCartHasZeroItemCount);
    RUN_TEST(AddSingleItemUpdatesTotal);
    RUN_TEST(AddMultipleItemsAccumulatesTotal);
    RUN_TEST(DiscountAppliedWhenTotalReachesOneHundred);
    RUN_TEST(NoDiscountJustUnderOneHundred);
    RUN_TEST(DiscountAppliedJustOverOneHundred);
    RUN_TEST(UpdateQuantityChangesTotal);
    RUN_TEST(UpdateQuantityToZeroRemovesItem);
    RUN_TEST(UpdateNonExistentItemReturnsFalse);
    RUN_TEST(RemoveItemDecreasesTotal);
    RUN_TEST(RemoveNonExistentItemReturnsFalse);
    RUN_TEST(AddSameItemTwiceIncreasesQuantity);

    print_test_summary();
    return get_test_result();
}
