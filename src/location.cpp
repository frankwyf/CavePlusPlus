#include "cave/location.h"

namespace cave {

char Location::display_char(bool has_player) const {
    bool blocking = is_blocking();
    bool has_items = false;

    for (const auto& t : things_) {
        if (!t->is_blocking()) {
            has_items = true;
            break;
        }
    }

    if (blocking)
        return 'X';
    if (has_items && has_player)
        return 'L';
    if (has_items)
        return '_';
    if (has_player)
        return '|';
    return '.';
}

} // namespace cave
