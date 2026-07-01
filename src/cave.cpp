#include "cave/cave.h"
#include "cave/items.h"
#include "cave/commands.h"

#include <stdexcept>
#include <memory>
#include <vector>

namespace cave {

Cave::Cave(int width, int height)
    : width_(width), height_(height)
{
    if (width < 5 || height < 5)
        throw std::invalid_argument("Cave dimensions must be at least 5x5");

    grid_.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));

    // Place rocks on the border
    for (int x = 0; x < width_; ++x) {
        for (int y = 0; y < height_; ++y) {
            if (x == 0 || y == 0 || x == width_ - 1 || y == height_ - 1)
                grid_[index(x, y)].add(std::make_unique<Rock>());
        }
    }

    // Place player in the center
    player_.set_position(*this, width_ / 2, height_ / 2);
}

Cave::Cave(const Cave& other)
    : width_(other.width_), height_(other.height_), grid_(other.grid_)
{
    player_.set_position(*this, other.player_.x(), other.player_.y());
}

Cave& Cave::operator=(const Cave& other) {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        grid_ = other.grid_;
        player_.set_position(*this, other.player_.x(), other.player_.y());
    }
    return *this;
}

Location& Cave::at(int x, int y) {
    return grid_[index(x, y)];
}

const Location& Cave::at(int x, int y) const {
    return grid_[index(x, y)];
}

void Cave::command(const std::string& input) {
    static std::vector<std::unique_ptr<Command>> commands;
    if (commands.empty()) {
        commands.push_back(std::make_unique<MoveCommand>());
        commands.push_back(std::make_unique<PlaceCommand>());
        commands.push_back(std::make_unique<ThrowCommand>());
        commands.push_back(std::make_unique<ExplodeCommand>());
    }

    for (auto& cmd : commands) {
        if (cmd->matches(input)) {
            cmd->execute(*this, input);
            return;
        }
    }

    std::cerr << "Unknown command: " << input << std::endl;
}

void Cave::show(std::ostream& os) const {
    const auto& player_loc = at(player_.x(), player_.y());
    const auto& items = player_loc.things();

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            bool is_player_here = (x == player_.x() && y == player_.y());
            os << at(x, y).display_char(is_player_here);
        }

        os << "  ";
        auto idx = static_cast<std::size_t>(y);
        if (idx < items.size() && items[idx]->name() != "__player__")
            os << items[idx]->name();

        os << '\n';
    }
    os << '\n';
}

} // namespace cave
