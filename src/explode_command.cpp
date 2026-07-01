#include "cave/commands.h"
#include "cave/items.h"

#include <vector>
#include <queue>

namespace cave {

void ExplodeCommand::execute(Cave& cave, const std::string& /*input*/, std::ostream& /*err*/) {
    int px = cave.player().x();
    int py = cave.player().y();

    int w = cave.width();
    int h = cave.height();

    // BFS to find all bombs connected (adjacently) to the player's vicinity
    std::vector<bool> exploded(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), false);
    std::queue<std::pair<int, int>> queue;

    auto idx = [w](int x, int y) -> std::size_t {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x);
    };

    // Seed: player's location and 4 adjacent cells
    static const int dx[] = {0, 1, -1, 0, 0};
    static const int dy[] = {0, 0, 0, -1, 1};

    for (int i = 0; i < 5; ++i) {
        int nx = px + dx[i];
        int ny = py + dy[i];
        if (nx >= 0 && ny >= 0 && nx < w && ny < h) {
            if (cave.at(nx, ny).has_bomb() && !exploded[idx(nx, ny)]) {
                exploded[idx(nx, ny)] = true;
                queue.push({nx, ny});
            }
        }
    }

    // BFS propagation: each exploding bomb triggers adjacent bombs
    while (!queue.empty()) {
        auto [cx, cy] = queue.front();
        queue.pop();

        for (int i = 1; i < 5; ++i) { // 4 cardinal directions
            int nx = cx + dx[i];
            int ny = cy + dy[i];
            if (nx >= 0 && ny >= 0 && nx < w && ny < h) {
                if (cave.at(nx, ny).has_bomb() && !exploded[idx(nx, ny)]) {
                    exploded[idx(nx, ny)] = true;
                    queue.push({nx, ny});
                }
            }
        }
    }

    // Destroy all items at exploded locations (preserve player marker if present)
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (exploded[idx(x, y)]) {
                Location& loc = cave.at(x, y);
                bool is_player_here = (x == px && y == py);
                loc.clear();
                if (is_player_here) {
                    // Re-place player at this location
                    cave.player().set_position(cave, px, py);
                }
            }
        }
    }
}

} // namespace cave
