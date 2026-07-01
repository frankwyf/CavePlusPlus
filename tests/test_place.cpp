#include "test_framework.h"

#include "cave/cave.h"

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);
    auto& player_loc = c.at(c.player().x(), c.player().y());

    std::size_t before = player_loc.things().size();

    c.command("place coin");
    c.command("place mushroom");
    c.command("place bomb");

    EXPECT_TRUE(t, player_loc.has_item("coin"));
    EXPECT_TRUE(t, player_loc.has_item("mushroom"));
    EXPECT_TRUE(t, player_loc.has_item("bomb"));

    c.command("place unknown");
    EXPECT_EQ(t, player_loc.things().size(), before + 3);

    return t.failures();
}
