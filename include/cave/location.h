#pragma once

#include "cave/thing.h"

#include <memory>
#include <vector>
#include <algorithm>
#include <string>

namespace cave {

/// Represents a single cell in the cave grid.
/// Owns all Thing instances placed at this location.
class Location {
public:
    Location() = default;
    ~Location() = default;

    Location(const Location& other) {
        things_.reserve(other.things_.size());
        for (const auto& t : other.things_)
            things_.push_back(t->clone());
    }

    Location& operator=(const Location& other) {
        if (this != &other) {
            Location tmp(other);
            std::swap(things_, tmp.things_);
        }
        return *this;
    }

    Location(Location&&) = default;
    Location& operator=(Location&&) = default;

    void add(std::unique_ptr<Thing> t) {
        things_.push_back(std::move(t));
    }

    void remove(const Thing* t) {
        things_.erase(
            std::remove_if(things_.begin(), things_.end(),
                [t](const std::unique_ptr<Thing>& p) { return p.get() == t; }),
            things_.end());
    }

    void clear() { things_.clear(); }

    [[nodiscard]] bool is_blocking() const {
        return std::any_of(things_.begin(), things_.end(),
            [](const auto& t) { return t->is_blocking(); });
    }

    [[nodiscard]] bool has_bomb() const {
        return std::any_of(things_.begin(), things_.end(),
            [](const auto& t) { return t->is_explosive(); });
    }

    [[nodiscard]] bool has_item(const std::string& item_name) const {
        return std::any_of(things_.begin(), things_.end(),
            [&](const auto& t) { return t->name() == item_name; });
    }

    [[nodiscard]] char display_char(bool has_player) const;

    [[nodiscard]] const std::vector<std::unique_ptr<Thing>>& things() const {
        return things_;
    }

    [[nodiscard]] std::vector<std::unique_ptr<Thing>>& things() {
        return things_;
    }

private:
    std::vector<std::unique_ptr<Thing>> things_;
};

} // namespace cave
