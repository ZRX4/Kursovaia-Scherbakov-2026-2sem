#pragma once

#include "poker_action.hpp"

#include <string>

namespace poker {
    class Table;
}

class BasePlayer;

class IBettingStrategy
{
public:
    virtual ~IBettingStrategy() = default;

    virtual poker::Action ChooseAction(const BasePlayer& player,
        const poker::Table& table) const = 0;

    virtual std::string Name() const = 0;
};
