#include "test_framework.h"

#include "cave/cave.h"

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);

    c.command("throw coin east");
    EXPECT_TRUE(t, c.at(5, 4).has_item("coin"));

    std::size_t east_count = c.at(5, 4).things().size();
    c.command("throw unknown east");
    EXPECT_EQ(t, c.at(5, 4).things().size(), east_count);

    c.command("throw coin nowhere");
    EXPECT_EQ(t, c.at(5, 4).things().size(), east_count);

    c.command("move west");
    c.command("move west");
    c.command("move west");
    EXPECT_EQ(t, c.player().x(), 1);
    c.command("throw coin west");
    EXPECT_TRUE(t, c.at(0, 4).is_blocking());
    EXPECT_TRUE(t, !c.at(0, 4).has_item("coin"));

    return t.failures();
}
