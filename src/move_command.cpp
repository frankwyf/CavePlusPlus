#include "cave/commands.h"
#include "cave/direction.h"

namespace cave {

bool parse_direction(const std::string& s, Direction& out) {
    if (s == "north") { out = Direction::North; return true; }
    if (s == "south") { out = Direction::South; return true; }
    if (s == "east")  { out = Direction::East;  return true; }
    if (s == "west")  { out = Direction::West;  return true; }
    return false;
}

void direction_offset(Direction dir, int& dx, int& dy) {
    dx = dy = 0;
    switch (dir) {
        case Direction::North: dy = -1; break;
        case Direction::South: dy =  1; break;
        case Direction::East:  dx =  1; break;
        case Direction::West:  dx = -1; break;
    }
}

// --- Command base ---

bool Command::matches(const std::string& input) const {
    auto space = input.find(' ');
    std::string word = (space != std::string::npos) ? input.substr(0, space) : input;
    return word == trigger_;
}

std::string Command::tail(const std::string& input) const {
    auto space = input.find(' ');
    if (space != std::string::npos)
        return input.substr(space + 1);
    return "";
}

// --- MoveCommand ---

void MoveCommand::execute(Cave& cave, const std::string& input, std::ostream& err) {
    std::string dir_str = tail(input);
    Direction dir;

    if (!parse_direction(dir_str, dir)) {
        err << "Unknown direction: " << dir_str << std::endl;
        return;
    }

    int dx, dy;
    direction_offset(dir, dx, dy);

    int new_x = cave.player().x() + dx;
    int new_y = cave.player().y() + dy;

    if (new_x < 0 || new_y < 0 || new_x >= cave.width() || new_y >= cave.height()) {
        err << "Can't walk into the void" << std::endl;
        return;
    }

    if (cave.at(new_x, new_y).is_blocking()) {
        err << "Something is blocking the way" << std::endl;
        return;
    }

    cave.player().set_position(cave, new_x, new_y);
}

} // namespace cave
