#pragma once

#include "cave/location.h"
#include "cave/player.h"
#include "cave/direction.h"

#include <memory>
#include <string>
#include <vector>
#include <iostream>

namespace cave {

/// The cave world: a 2D grid of Locations plus a Player.
class Cave {
public:
    /// Construct a cave of the given dimensions.
    /// @throws std::invalid_argument if width or height < 5.
    Cave(int width, int height);
    ~Cave() = default;

    // Deep copy support
    Cave(const Cave& other);
    Cave& operator=(const Cave& other);

    // Move support
    Cave(Cave&&) = default;
    Cave& operator=(Cave&&) = default;

    /// Process a user command string.
    void command(const std::string& input);

    /// Render the cave to the given output stream.
    void show(std::ostream& os = std::cout) const;

    [[nodiscard]] int width() const { return width_; }
    [[nodiscard]] int height() const { return height_; }

    [[nodiscard]] Location& at(int x, int y);
    [[nodiscard]] const Location& at(int x, int y) const;

    [[nodiscard]] Player& player() { return player_; }
    [[nodiscard]] const Player& player() const { return player_; }

private:
    int width_;
    int height_;
    std::vector<Location> grid_;
    Player player_;

    [[nodiscard]] std::size_t index(int x, int y) const {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) + static_cast<std::size_t>(x);
    }
};

} // namespace cave
