#include "test_framework.h"

#include "cave/cave.h"

#include <sstream>
#include <string>

int main() {
    testfw::Context t;

    cave::Cave c(8, 8);

    std::ostringstream captured;
    auto* old_err = std::cerr.rdbuf(captured.rdbuf());

    c.command("unknown");
    c.command("throw coin");
    c.command("place invalid_item");

    c.command("move west");
    c.command("move west");
    c.command("move west");
    EXPECT_EQ(t, c.player().x(), 1);
    EXPECT_EQ(t, c.player().y(), 4);

    c.command("move west");
    c.command("throw coin west");

    c.command("explode");
    EXPECT_EQ(t, c.player().x(), 1);
    EXPECT_EQ(t, c.player().y(), 4);

    std::cerr.rdbuf(old_err);

    const std::string output = captured.str();
    EXPECT_TRUE(t, output.find("Unknown command: unknown") != std::string::npos);
    EXPECT_TRUE(t, output.find("Usage: throw <item> <direction>") != std::string::npos);
    EXPECT_TRUE(t, output.find("Unknown item: invalid_item") != std::string::npos);
    EXPECT_TRUE(t, output.find("Something is blocking the way") != std::string::npos);
    EXPECT_TRUE(t, output.find("The location is blocking") != std::string::npos);

    return t.failures();
}
