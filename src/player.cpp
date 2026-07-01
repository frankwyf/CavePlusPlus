#include "cave/player.h"
#include "cave/cave.h"
#include "cave/thing.h"

#include <memory>
#include <string>

namespace cave {

namespace {

/// A marker Thing representing the player on the grid (used for display logic).
class PlayerMarker final : public Thing {
public:
    [[nodiscard]] std::string name() const override { return "__player__"; }
    [[nodiscard]] std::unique_ptr<Thing> clone() const override {
        return std::make_unique<PlayerMarker>();
    }
};

} // anonymous namespace

void Player::set_position(Cave& cave, int new_x, int new_y) {
    // Remove marker from old position
    if (x_ >= 0 && y_ >= 0) {
        auto& old_loc = cave.at(x_, y_);
        const auto& things = old_loc.things();
        for (auto it = things.begin(); it != things.end(); ++it) {
            if ((*it)->name() == "__player__") {
                old_loc.remove(it->get());
                break;
            }
        }
    }

    x_ = new_x;
    y_ = new_y;

    cave.at(x_, y_).add(std::make_unique<PlayerMarker>());
}

} // namespace cave
