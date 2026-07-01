#include "test_framework.h"

#include "cave/cave.h"

#include <stdexcept>

int main() {
    testfw::Context t;

    bool threw = false;
    try {
        cave::Cave bad(4, 5);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    EXPECT_TRUE(t, threw);

    cave::Cave c(8, 8);
    EXPECT_EQ(t, c.width(), 8);
    EXPECT_EQ(t, c.height(), 8);

    EXPECT_EQ(t, c.player().x(), 4);
    EXPECT_EQ(t, c.player().y(), 4);

    EXPECT_TRUE(t, c.at(0, 0).is_blocking());
    EXPECT_TRUE(t, c.at(7, 7).is_blocking());
    EXPECT_TRUE(t, c.at(0, 4).is_blocking());
    EXPECT_TRUE(t, c.at(4, 0).is_blocking());

    EXPECT_TRUE(t, !c.at(4, 4).is_blocking());

    return t.failures();
}
