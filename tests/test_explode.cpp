#include "test_framework.h"

#include "cave/cave.h"
#include "cave/items.h"

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);

    c.at(4, 4).add(std::make_unique<cave::Bomb>());
    c.at(5, 4).add(std::make_unique<cave::Bomb>());
    c.at(6, 4).add(std::make_unique<cave::Bomb>());
    c.at(6, 5).add(std::make_unique<cave::Bomb>());

    c.at(1, 1).add(std::make_unique<cave::Bomb>());

    c.command("explode");

    EXPECT_TRUE(t, !c.at(4, 4).has_bomb());
    EXPECT_TRUE(t, !c.at(5, 4).has_bomb());
    EXPECT_TRUE(t, !c.at(6, 4).has_bomb());
    EXPECT_TRUE(t, !c.at(6, 5).has_bomb());

    EXPECT_TRUE(t, c.at(1, 1).has_bomb());
    EXPECT_EQ(t, c.player().x(), 4);
    EXPECT_EQ(t, c.player().y(), 4);

    return t.failures();
}
