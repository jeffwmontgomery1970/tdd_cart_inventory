#ifndef SIMPLE_TEST_H
#define SIMPLE_TEST_H

#include <cstdio>
#include <cmath>
#include <string>

struct TestContext {
    int passed{0};
    int failed{0};
    const char* current_test{nullptr};
};

inline TestContext& get_test_ctx() {
    static TestContext ctx;
    return ctx;
}

// ── Assertions ────────────────────────────────────────────────────────────────

#define ASSERT_EQUAL(actual, expected)                                        \
    do {                                                                      \
        if ((actual) != (expected)) {                                         \
            std::printf("  FAIL: %s\n", get_test_ctx().current_test);        \
            std::printf("    Expected: %d, Got: %d\n",                       \
                        (int)(expected), (int)(actual));                      \
            get_test_ctx().failed++;                                          \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_INT_EQ(actual, expected) ASSERT_EQUAL(actual, expected)

#define ASSERT_BOOL_TRUE(expr)                                                \
    do {                                                                      \
        if (!(expr)) {                                                        \
            std::printf("  FAIL: %s\n", get_test_ctx().current_test);        \
            std::printf("    Expected true, got false: %s\n", #expr);        \
            get_test_ctx().failed++;                                          \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_BOOL_FALSE(expr)                                               \
    do {                                                                      \
        if ((expr)) {                                                         \
            std::printf("  FAIL: %s\n", get_test_ctx().current_test);        \
            std::printf("    Expected false, got true: %s\n", #expr);        \
            get_test_ctx().failed++;                                          \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_DOUBLE_EQ(actual, expected)                                    \
    do {                                                                      \
        if (std::fabs((actual) - (expected)) > 1e-6) {                       \
            std::printf("  FAIL: %s\n", get_test_ctx().current_test);        \
            std::printf("    Expected: %f, Got: %f\n",                       \
                        (double)(expected), (double)(actual));                \
            get_test_ctx().failed++;                                          \
            return;                                                           \
        }                                                                     \
    } while (0)

#define ASSERT_STR_EQ(actual, expected)                                       \
    do {                                                                      \
        if (std::string(actual) != std::string(expected)) {                  \
            std::printf("  FAIL: %s\n", get_test_ctx().current_test);        \
            std::printf("    Expected: \"%s\", Got: \"%s\"\n",               \
                        (expected), (actual));                                \
            get_test_ctx().failed++;                                          \
            return;                                                           \
        }                                                                     \
    } while (0)

// ── Test registration ─────────────────────────────────────────────────────────

#define TEST(name)                                                            \
    void test_##name();                                                       \
    void run_##name() {                                                       \
        int failed_before = get_test_ctx().failed;                           \
        get_test_ctx().current_test = #name;                                  \
        std::printf("  Running: %s\n", #name);                               \
        test_##name();                                                        \
        if (get_test_ctx().failed == failed_before) {                        \
            std::printf("  PASS: %s\n", #name);                              \
            get_test_ctx().passed++;                                          \
        }                                                                     \
    }                                                                         \
    void test_##name()

#define RUN_TEST(name) run_##name()

// ── Summary ───────────────────────────────────────────────────────────────────

inline void print_test_summary() {
    const auto& ctx = get_test_ctx();
    std::printf("\n========== Test Summary ==========\n");
    std::printf("Passed: %d\n", ctx.passed);
    std::printf("Failed: %d\n", ctx.failed);
    std::printf("Total:  %d\n", ctx.passed + ctx.failed);
    std::printf("==================================\n");
}

inline int get_test_result() {
    return get_test_ctx().failed == 0 ? 0 : 1;
}

#endif // SIMPLE_TEST_H
