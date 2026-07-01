#pragma once

#include <iostream>
#include <string>

namespace testfw {

class Context {
public:
    void expect_true(bool cond, const std::string& expr, const char* file, int line) {
        if (!cond) {
            ++failures_;
            std::cerr << file << ":" << line << " expectation failed: " << expr << '\n';
        }
    }

    template <typename T, typename U>
    void expect_eq(const T& actual, const U& expected, const char* actual_expr, const char* expected_expr, const char* file, int line) {
        if (!(actual == expected)) {
            ++failures_;
            std::cerr << file << ":" << line << " expectation failed: "
                      << actual_expr << " == " << expected_expr
                      << " (actual=" << actual << ", expected=" << expected << ")\n";
        }
    }

    int failures() const { return failures_; }

private:
    int failures_ = 0;
};

} // namespace testfw

#define EXPECT_TRUE(ctx, expr) (ctx).expect_true((expr), #expr, __FILE__, __LINE__)
#define EXPECT_EQ(ctx, actual, expected) (ctx).expect_eq((actual), (expected), #actual, #expected, __FILE__, __LINE__)
