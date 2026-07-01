#include "test_framework.h"

#include "cave/cave.h"

#include <sstream>
#include <string>

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);

    c.command("move south");
    c.command("move east");
    EXPECT_EQ(t, c.player().x(), 5);
    EXPECT_EQ(t, c.player().y(), 5);

    c.command("move north");
    c.command("move north");
    c.command("move north");
    c.command("move north");
    EXPECT_EQ(t, c.player().y(), 1);

    std::ostringstream captured;
    auto* old_err = std::cerr.rdbuf(captured.rdbuf());
    c.command("throw coin north");
    std::cerr.rdbuf(old_err);

    EXPECT_TRUE(t, captured.str().find("The location is blocking") != std::string::npos);

    c.command("place coin");
    c.command("explode");

    std::ostringstream map;
    c.show(map);
    const std::string rendered = map.str();

    EXPECT_TRUE(t, rendered.find('X') != std::string::npos);
    EXPECT_TRUE(t, rendered.find('|') != std::string::npos || rendered.find('L') != std::string::npos);
    EXPECT_TRUE(t, rendered.find("coin") != std::string::npos);

    return t.failures();
}
