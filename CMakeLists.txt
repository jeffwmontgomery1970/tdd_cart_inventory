cmake_minimum_required(VERSION 3.10)
project(TddCartInventory CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(CART_SOURCES src/cart.cpp)
set(INVENTORY_SOURCES src/inventory.cpp)

# Libraries
add_library(cart STATIC ${CART_SOURCES})
target_include_directories(cart PUBLIC include)

add_library(inventory STATIC ${INVENTORY_SOURCES})
target_include_directories(inventory PUBLIC include)

# Main application
add_executable(cart_inventory_app src/main.cpp)
target_link_libraries(cart_inventory_app PRIVATE cart inventory)

# Test executables
add_executable(cart_tests tests/cart_test.cpp)
target_include_directories(cart_tests PRIVATE include)
target_link_libraries(cart_tests PRIVATE cart)

add_executable(inventory_tests tests/inventory_test.cpp)
target_include_directories(inventory_tests PRIVATE include)
target_link_libraries(inventory_tests PRIVATE inventory)

# Enable testing
enable_testing()
add_test(NAME CartTests      COMMAND cart_tests)
add_test(NAME InventoryTests COMMAND inventory_tests)
