#include "test_framework.h"

#include "cave/cave.h"

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);

    c.command("move north");
    EXPECT_EQ(t, c.player().x(), 4);
    EXPECT_EQ(t, c.player().y(), 3);

    c.command("move north");
    c.command("move north");
    c.command("move north");
    EXPECT_EQ(t, c.player().x(), 4);
    EXPECT_EQ(t, c.player().y(), 1);

    c.command("move invalid");
    EXPECT_EQ(t, c.player().x(), 4);
    EXPECT_EQ(t, c.player().y(), 1);

    return t.failures();
}
