#include "betting_strategies.hpp"

#include "base_player.hpp"
#include "combination.hpp"
#include "table.hpp"

#include <algorithm>
#include <array>
#include <utility>

namespace {

    enum class Strength {
        Weak,
        Medium,
        Strong
    };

    bool HasFlushDraw(const BasePlayer& player, const poker::Table& table)
    {
        const auto& community = table.GetCommunityCards();
        const auto& hole = player.GetHand().Cards();

        if (community.size() < 3 || community.size() >= 5)
        {
            return false;
        }

        std::array<int, 4> suitCount{};
        auto addCard = [&suitCount](const poker::Card& card) {
            const int suit = static_cast<int>(card.GetSuit());
            if (suit >= 0 && suit < 4) ++suitCount[static_cast<std::size_t>(suit)];
        };

        for (const poker::Card& card : hole) addCard(card);
        for (const poker::Card& card : community) addCard(card);

        return std::any_of(suitCount.begin(), suitCount.end(),
            [](int count) { return count == 4; });
    }

    Strength PreflopStrength(const BasePlayer& player)
    {
        const auto& hole = player.GetHand().Cards();
        if (hole.size() < 2)
        {
            return Strength::Weak;
        }

        const int first = static_cast<int>(hole[0].GetRank());
        const int second = static_cast<int>(hole[1].GetRank());
        const int high = std::max(first, second);
        const int low = std::min(first, second);
        const bool pair = first == second;
        const bool suited = hole[0].GetSuit() == hole[1].GetSuit();

        if (pair)
        {
            return high >= 10 ? Strength::Strong : Strength::Medium; // TT+
        }

        if (high == 14 && low >= 12) return Strength::Strong; // AK, AQ
        if (high >= 13 && low >= 12) return Strength::Strong; // KQ
        if (high == 14 && low >= 9) return Strength::Medium;  // A9+
        if (high >= 12 && low >= 10) return Strength::Medium; // QJ, QT, KJ, KT
        if (suited && high >= 10 && low >= 8) return Strength::Medium;
        return Strength::Weak;
    }

    Strength PostflopStrength(const BasePlayer& player, const poker::Table& table)
    {
        const poker::Combination combination =
            player.GetHand().FindBestCombination(table.GetCommunityCards());

        const poker::HandCategory category = combination.GetCategory();

        if (category >= poker::HandCategory::TwoPair)
        {
            return Strength::Strong;
        }

        if (category == poker::HandCategory::Pair)
        {
            if (HasFlushDraw(player, table))
            {
                return Strength::Strong;
            }

            const int pairRank = combination.GetTiebreak().empty()
                ? 0 : combination.GetTiebreak().front();
            int boardHigh = 0;
            for (const poker::Card& card : table.GetCommunityCards())
            {
                boardHigh = std::max(boardHigh, static_cast<int>(card.GetRank()));
            }

            if (pairRank >= 12 && pairRank >= boardHigh)
            {
                return Strength::Strong; // топ-пара A/K
            }
            return Strength::Medium;
        }

        if (category == poker::HandCategory::HighCard
            && HasFlushDraw(player, table))
        {
            return Strength::Medium;
        }

        return Strength::Weak;
    }

    Strength HandStrength(const BasePlayer& player, const poker::Table& table)
    {
        if (table.GetCommunityCards().empty())
        {
            return PreflopStrength(player);
        }
        return PostflopStrength(player, table);
    }

    int ToCall(const BasePlayer& player, const poker::Table& table)
    {
        return std::max(0, table.GetCurrentBet() - player.GetCurrentBetInRound());
    }

    double PotOdds(const BasePlayer& player, const poker::Table& table)
    {
        const int toCall = ToCall(player, table);
        if (toCall <= 0) return 0.0;
        const double potAfterCall = static_cast<double>(table.Pot() + toCall);
        return static_cast<double>(toCall) / potAfterCall;
    }

    bool CanRaise(const BasePlayer& player, const poker::Table& table)
    {
        if (table.GetRaiseCount() >= 3)
        {
            return false;
        }

        const int currentBet = table.GetCurrentBet();
        const int minTarget = currentBet
            + std::max(table.GetMinRaise(), table.GetBigBlind());
        const int maxTarget = player.GetCurrentBetInRound() + player.GetStack();

        return maxTarget >= minTarget && player.GetStack() > 0;
    }

    int RaiseTarget(const BasePlayer& player, const poker::Table& table)
    {
        const int currentBet = table.GetCurrentBet();
        const int minRaise = std::max(table.GetMinRaise(), table.GetBigBlind());
        const int minTarget = currentBet + minRaise;
        const int maxTarget = player.GetCurrentBetInRound() + player.GetStack();

        const int potBet = std::max(table.GetBigBlind(), table.Pot() / 2);
        int target = currentBet + std::max(minRaise, potBet);
        target = std::min(target, maxTarget);
        if (target < minTarget) target = minTarget;
        return target;
    }

    poker::Action MakeRaiseOrFallback(const BasePlayer& player,
        const poker::Table& table,
        Strength strength)
    {
        const int toCall = ToCall(player, table);

        if (strength == Strength::Strong && CanRaise(player, table))
        {
            return poker::Action{ poker::ActionType::Raise,
                RaiseTarget(player, table) };
        }

        if (toCall == 0)
        {
            return poker::Action{ poker::ActionType::Check, 0 };
        }

        if (player.GetStack() > 0)
        {
            // Если фишек меньше ставки, Call сам станет олл-ином.
            return poker::Action{ poker::ActionType::Call, 0 };
        }

        return poker::Action{ poker::ActionType::Fold, 0 };
    }

} // namespace

poker::Action AggressiveStrategy::ChooseAction(const BasePlayer& player,
    const poker::Table& table) const
{
    const int toCall = ToCall(player, table);
    const Strength strength = HandStrength(player, table);

    if (strength == Strength::Strong)
    {
        return MakeRaiseOrFallback(player, table, strength);
    }

    if (toCall == 0)
    {
        return poker::Action{ poker::ActionType::Check, 0 };
    }

    if (strength == Strength::Medium)
    {
        if (toCall <= player.GetStack()
            && (toCall <= table.GetBigBlind() * 2 || PotOdds(player, table) <= 0.35))
        {
            return poker::Action{ poker::ActionType::Call, 0 };
        }
        if (player.GetStack() > 0 && toCall <= player.GetStack() / 3)
        {
            return poker::Action{ poker::ActionType::Call, 0 };
        }
        return poker::Action{ poker::ActionType::Fold, 0 };
    }

    // Weak hand: дёшево зайти можно, дорого — фолд.
    if (toCall <= player.GetStack() && toCall <= table.GetBigBlind() / 2)
    {
        return poker::Action{ poker::ActionType::Call, 0 };
    }
    return poker::Action{ poker::ActionType::Fold, 0 };
}

std::string AggressiveStrategy::Name() const
{
    return "Aggressive";
}

poker::Action PassiveStrategy::ChooseAction(const BasePlayer& player,
    const poker::Table& table) const
{
    const int toCall = ToCall(player, table);
    const Strength strength = HandStrength(player, table);

    if (toCall == 0)
    {
        return poker::Action{ poker::ActionType::Check, 0 };
    }

    if (strength == Strength::Strong)
    {
        return poker::Action{ poker::ActionType::Call, 0 };
    }

    if (strength == Strength::Medium)
    {
        if (toCall <= player.GetStack()
            && (toCall <= table.GetBigBlind() * 2 || PotOdds(player, table) <= 0.40))
        {
            return poker::Action{ poker::ActionType::Call, 0 };
        }
        if (player.GetStack() > 0 && toCall <= player.GetStack() / 3)
        {
            return poker::Action{ poker::ActionType::Call, 0 };
        }
        return poker::Action{ poker::ActionType::Fold, 0 };
    }

    if (toCall <= player.GetStack() && toCall <= table.GetBigBlind() / 2)
    {
        return poker::Action{ poker::ActionType::Call, 0 };
    }
    return poker::Action{ poker::ActionType::Fold, 0 };
}

std::string PassiveStrategy::Name() const
{
    return "Passive";
}
