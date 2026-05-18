add_executable(test_cart
    test_cart.c
)

target_link_libraries(test_cart PRIVATE cart)
target_include_directories(test_cart PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME test_cart COMMAND test_cart)
