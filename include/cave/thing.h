#pragma once

#include <string>
#include <memory>

namespace cave {

/// Base class for all entities that can exist in a cave location.
class Thing {
public:
    Thing() = default;
    virtual ~Thing() = default;

    Thing(const Thing&) = default;
    Thing& operator=(const Thing&) = default;
    Thing(Thing&&) = default;
    Thing& operator=(Thing&&) = default;

    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual std::unique_ptr<Thing> clone() const = 0;
    [[nodiscard]] virtual bool is_blocking() const { return false; }
    [[nodiscard]] virtual bool is_explosive() const { return false; }
};

} // namespace cave
