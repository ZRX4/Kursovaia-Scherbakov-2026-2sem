#pragma once

#include "i_betting_strategy.hpp"

class AggressiveStrategy final : public IBettingStrategy
{
public:
    poker::Action ChooseAction(const BasePlayer& player,
        const poker::Table& table) const override;
    std::string Name() const override;
};

class PassiveStrategy final : public IBettingStrategy
{
public:
    poker::Action ChooseAction(const BasePlayer& player,
        const poker::Table& table) const override;
    std::string Name() const override;
};
