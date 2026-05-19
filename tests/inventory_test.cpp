#include "simple_test.h"
#include "inventory.hpp"

TEST(EmptyInventoryHasZeroProducts) {
    Inventory inv;
    ASSERT_INT_EQ(inv.getProductCount(), 0);
}

TEST(AddProductIncreasesProductCount) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 100);
    ASSERT_INT_EQ(inv.getProductCount(), 1);
}

TEST(AddedProductIsInStock) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 50);
    ASSERT_BOOL_TRUE(inv.isInStock("Apple"));
}

TEST(AddedProductHasCorrectStockLevel) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 50);
    ASSERT_INT_EQ(inv.getStock("Apple"), 50);
}

TEST(ProductWithZeroStockIsNotInStock) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 0);
    ASSERT_BOOL_FALSE(inv.isInStock("Apple"));
}

TEST(RestockIncreasesStockLevel) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 10);
    inv.restock("Apple", 20);
    ASSERT_INT_EQ(inv.getStock("Apple"), 30);
}

TEST(RestockNonExistentProductReturnsFalse) {
    Inventory inv;
    bool result = inv.restock("Ghost", 10);
    ASSERT_BOOL_FALSE(result);
}

TEST(DestockDecreasesStockLevel) {
    Inventory inv;
    inv.addProduct("Banana", 2.25, 40);
    inv.destock("Banana", 15);
    ASSERT_INT_EQ(inv.getStock("Banana"), 25);
}

TEST(DestockBeyondAvailableReturnsFalse) {
    Inventory inv;
    inv.addProduct("Banana", 2.25, 5);
    bool result = inv.destock("Banana", 10);
    ASSERT_BOOL_FALSE(result);
    ASSERT_INT_EQ(inv.getStock("Banana"), 5);
}

TEST(DestockNonExistentProductReturnsFalse) {
    Inventory inv;
    bool result = inv.destock("Ghost", 5);
    ASSERT_BOOL_FALSE(result);
}

TEST(RemoveProductDecreasesProductCount) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 100);
    inv.addProduct("Banana", 2.25, 80);
    inv.removeProduct("Apple");
    ASSERT_INT_EQ(inv.getProductCount(), 1);
    ASSERT_BOOL_FALSE(inv.isInStock("Apple"));
}

TEST(RemoveNonExistentProductReturnsFalse) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 100);
    bool result = inv.removeProduct("Ghost");
    ASSERT_BOOL_FALSE(result);
    ASSERT_INT_EQ(inv.getProductCount(), 1);
}

TEST(AddSameProductTwiceAccumulatesStock) {
    Inventory inv;
    inv.addProduct("Apple", 1.50, 30);
    inv.addProduct("Apple", 1.50, 20);
    ASSERT_INT_EQ(inv.getProductCount(), 1);
    ASSERT_INT_EQ(inv.getStock("Apple"), 50);
}

TEST(GetStockOfNonExistentProductReturnsMinusOne) {
    Inventory inv;
    ASSERT_INT_EQ(inv.getStock("Ghost"), -1);
}

int main() {
    std::printf("========== Running Inventory Tests ==========\n\n");

    RUN_TEST(EmptyInventoryHasZeroProducts);
    RUN_TEST(AddProductIncreasesProductCount);
    RUN_TEST(AddedProductIsInStock);
    RUN_TEST(AddedProductHasCorrectStockLevel);
    RUN_TEST(ProductWithZeroStockIsNotInStock);
    RUN_TEST(RestockIncreasesStockLevel);
    RUN_TEST(RestockNonExistentProductReturnsFalse);
    RUN_TEST(DestockDecreasesStockLevel);
    RUN_TEST(DestockBeyondAvailableReturnsFalse);
    RUN_TEST(DestockNonExistentProductReturnsFalse);
    RUN_TEST(RemoveProductDecreasesProductCount);
    RUN_TEST(RemoveNonExistentProductReturnsFalse);
    RUN_TEST(AddSameProductTwiceAccumulatesStock);
    RUN_TEST(GetStockOfNonExistentProductReturnsMinusOne);

    print_test_summary();
    return get_test_result();
}
