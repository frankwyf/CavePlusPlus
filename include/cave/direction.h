#pragma once

#include <string>

namespace cave {

/// Cardinal directions for movement and throwing.
enum class Direction { North, South, East, West };

/// Parse a direction string. Returns true on success.
[[nodiscard]] bool parse_direction(const std::string& s, Direction& out);

/// Get the (dx, dy) offset for a direction.
void direction_offset(Direction dir, int& dx, int& dy);

} // namespace cave
