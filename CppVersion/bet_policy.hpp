#pragma once

#include "chips.hpp"

#include <functional>
#include <utility>

class BetPolicy
{
public:
    using Rule = std::function<Chips(Chips currentBet, int stack)>;

    explicit BetPolicy(Rule rule)
        : m_rule{ std::move(rule) }
    {
    }

    void SetRule(Rule rule)
    {
        m_rule = std::move(rule);
    }

    [[nodiscard]] Chips Decide(Chips currentBet, int stack) const
    {
        return m_rule(currentBet, stack);
    }

private:
    Rule m_rule;
};