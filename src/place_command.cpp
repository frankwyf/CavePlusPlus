#include "cave/commands.h"
#include "cave/items.h"

#include <memory>

namespace cave {

void PlaceCommand::execute(Cave& cave, const std::string& input, std::ostream& err) {
    std::string item = tail(input);
    Location& loc = cave.at(cave.player().x(), cave.player().y());

    if (item == "coin")
        loc.add(std::make_unique<Coin>());
    else if (item == "mushroom")
        loc.add(std::make_unique<Mushroom>());
    else if (item == "bomb")
        loc.add(std::make_unique<Bomb>());
    else
        err << "Unknown item: " << item << std::endl;
}

} // namespace cave
