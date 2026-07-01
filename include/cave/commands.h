#pragma once

#include "cave/cave.h"

#include <string>

namespace cave {

/// Interface for all user commands.
class Command {
public:
    explicit Command(std::string trigger) : trigger_(std::move(trigger)) {}
    virtual ~Command() = default;

    [[nodiscard]] virtual bool matches(const std::string& input) const;
    virtual void execute(Cave& cave, const std::string& input, std::ostream& err = std::cerr) = 0;

protected:
    [[nodiscard]] std::string tail(const std::string& input) const;

private:
    std::string trigger_;
};

/// Move the player in a cardinal direction.
class MoveCommand final : public Command {
public:
    MoveCommand() : Command("move") {}
    void execute(Cave& cave, const std::string& input, std::ostream& err = std::cerr) override;
};

/// Place an item at the player's current location.
class PlaceCommand final : public Command {
public:
    PlaceCommand() : Command("place") {}
    void execute(Cave& cave, const std::string& input, std::ostream& err = std::cerr) override;
};

/// Throw an item to an adjacent location.
class ThrowCommand final : public Command {
public:
    ThrowCommand() : Command("throw") {}
    void execute(Cave& cave, const std::string& input, std::ostream& err = std::cerr) override;
};

/// Trigger chain explosions starting from the player's vicinity.
class ExplodeCommand final : public Command {
public:
    ExplodeCommand() : Command("explode") {}
    void execute(Cave& cave, const std::string& input, std::ostream& err = std::cerr) override;
};

} // namespace cave
