#include "cave/commands.h"
#include "cave/items.h"
#include "cave/direction.h"

#include <memory>

namespace cave {

void ThrowCommand::execute(Cave& cave, const std::string& input, std::ostream& err) {
    std::string args = tail(input);
    auto space = args.find(' ');

    if (space == std::string::npos) {
        err << "Usage: throw <item> <direction>" << std::endl;
        return;
    }

    std::string item_name = args.substr(0, space);
    std::string dir_str = args.substr(space + 1);

    Direction dir;
    if (!parse_direction(dir_str, dir)) {
        err << "Unknown direction: " << dir_str << std::endl;
        return;
    }

    int dx, dy;
    direction_offset(dir, dx, dy);

    int target_x = cave.player().x() + dx;
    int target_y = cave.player().y() + dy;

    if (target_x < 0 || target_y < 0 || target_x >= cave.width() || target_y >= cave.height()) {
        err << "Can't throw into the void" << std::endl;
        return;
    }

    Location& target = cave.at(target_x, target_y);
    if (target.is_blocking()) {
        err << "The location is blocking" << std::endl;
        return;
    }

    // Create the appropriate item
    std::unique_ptr<Thing> item;
    if (item_name == "coin")
        item = std::make_unique<Coin>();
    else if (item_name == "mushroom")
        item = std::make_unique<Mushroom>();
    else if (item_name == "bomb")
        item = std::make_unique<Bomb>();
    else {
        err << "Unknown item: " << item_name << std::endl;
        return;
    }

    target.add(std::move(item));
}

} // namespace cave
