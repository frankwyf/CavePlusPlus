#pragma once

namespace cave {

class Cave;

/// Represents the player character navigating the cave.
class Player {
public:
    Player() = default;

    void set_position(Cave& cave, int new_x, int new_y);

    [[nodiscard]] int x() const { return x_; }
    [[nodiscard]] int y() const { return y_; }

private:
    int x_ = -1;
    int y_ = -1;
};

} // namespace cave
