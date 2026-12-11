#pragma once

#include "chips.hpp"

#include <algorithm>
#include <string>
#include <variant>
#include <vector>

struct FoldAction
{
};

struct CheckAction
{
};

struct CallAction
{
};

struct RaiseAction
{
    Chips amount{};
};

struct AllInAction
{
    Chips amount{};
};

using PlayerDecision =std::variant<FoldAction, CheckAction, CallAction, RaiseAction, AllInAction>;


template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

[[nodiscard]] inline std::string DescribeDecision(const PlayerDecision& decision)
{
    return std::visit(Overloaded{
        [](const FoldAction&) {
            return std::string{ "fold" };
        },
        [](const CheckAction&) {
            return std::string{ "check" };
        },
        [](const CallAction&) {
            return std::string{ "call" };
        },
        [](const RaiseAction& action) {
            return "raise " + std::to_string(action.amount.GetAmount()) + " chips";
        },
        [](const AllInAction& action) {
            return "all-in " + std::to_string(action.amount.GetAmount()) + " chips";
        },
        }, decision);
}


[[nodiscard]] inline Chips TotalAmount(const std::vector<PlayerDecision>& decisions)
{
    Chips total{};

    std::ranges::for_each(decisions, [&total](const PlayerDecision& decision) {
        std::visit([&total](const auto& concrete) {
            if constexpr (requires { concrete.amount; })
            {
                total += concrete.amount;
            }
            }, decision);
        });

    return total;
}