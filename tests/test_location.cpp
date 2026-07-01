#include "test_framework.h"

#include "cave/location.h"
#include "cave/items.h"

using cave::Bomb;
using cave::Coin;
using cave::Location;
using cave::Rock;

int main() {
    testfw::Context t;

    Location loc;
    EXPECT_EQ(t, loc.display_char(false), '.');

    loc.add(std::make_unique<Coin>());
    EXPECT_TRUE(t, loc.has_item("coin"));
    EXPECT_EQ(t, loc.display_char(false), '_');
    EXPECT_EQ(t, loc.display_char(true), 'L');

    loc.add(std::make_unique<Rock>());
    EXPECT_TRUE(t, loc.is_blocking());
    EXPECT_EQ(t, loc.display_char(true), 'X');

    Location bombs;
    bombs.add(std::make_unique<Bomb>());
    EXPECT_TRUE(t, bombs.has_bomb());

    Location copied = loc;
    EXPECT_TRUE(t, copied.has_item("coin"));
    EXPECT_TRUE(t, copied.is_blocking());

    loc.clear();
    EXPECT_EQ(t, loc.display_char(false), '.');
    EXPECT_TRUE(t, copied.has_item("coin"));

    return t.failures();
}
