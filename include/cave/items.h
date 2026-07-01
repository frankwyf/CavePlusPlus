#pragma once

#include "cave/thing.h"

namespace cave {

/// A solid rock that blocks movement.
class Rock final : public Thing {
public:
    [[nodiscard]] std::string name() const override { return "rock"; }
    [[nodiscard]] std::unique_ptr<Thing> clone() const override {
        return std::make_unique<Rock>();
    }
    [[nodiscard]] bool is_blocking() const override { return true; }
};

/// A collectible coin.
class Coin final : public Thing {
public:
    [[nodiscard]] std::string name() const override { return "coin"; }
    [[nodiscard]] std::unique_ptr<Thing> clone() const override {
        return std::make_unique<Coin>();
    }
};

/// A glowing mushroom found in dark caves.
class Mushroom final : public Thing {
public:
    [[nodiscard]] std::string name() const override { return "mushroom"; }
    [[nodiscard]] std::unique_ptr<Thing> clone() const override {
        return std::make_unique<Mushroom>();
    }
};

/// An explosive device that can trigger chain reactions.
class Bomb final : public Thing {
public:
    [[nodiscard]] std::string name() const override { return "bomb"; }
    [[nodiscard]] std::unique_ptr<Thing> clone() const override {
        return std::make_unique<Bomb>();
    }
    [[nodiscard]] bool is_explosive() const override { return true; }
};

} // namespace cave
