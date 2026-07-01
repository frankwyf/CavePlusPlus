#include "test_framework.h"

#include "cave/cave.h"

int main() {
    testfw::Context t;

    cave::Cave original(8, 8);
    original.command("place coin");
    original.command("throw bomb east");
    original.command("move south");

    cave::Cave copied = original;

    original.command("move east");
    original.command("place mushroom");

    EXPECT_EQ(t, copied.player().x(), 4);
    EXPECT_EQ(t, copied.player().y(), 5);

    EXPECT_TRUE(t, copied.at(4, 4).has_item("coin"));
    EXPECT_TRUE(t, copied.at(5, 4).has_item("bomb"));
    EXPECT_TRUE(t, !copied.at(5, 5).has_item("mushroom"));

    EXPECT_EQ(t, original.player().x(), 5);
    EXPECT_EQ(t, original.player().y(), 5);

    return t.failures();
}
