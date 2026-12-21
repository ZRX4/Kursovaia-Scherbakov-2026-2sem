#include "bet_policy.hpp"
#include "betting_strategies.hpp"
#include "bot_player.hpp"
#include "chips.hpp"
#include "chips_utils.hpp"
#include "human_player.hpp"
#include "player_decision.hpp"
#include "player_table.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>

int main()
{
    std::cout << "=== Lab 7: containers, algorithms and lambdas ===\n";
    std::cout << std::boolalpha;

    // 1. std::array + std::span
    std::cout << "\n--- 1. std::array and std::span ---\n";
    std::cout << "small blind = " << BLINDS[0] << "\n";
    std::cout << "big blind   = " << BLINDS[1] << "\n";
    std::cout << "Sum(BLINDS) = " << Sum(BLINDS) << "\n";
    std::cout << "Sum(first 1) = " << Sum(std::span{ BLINDS }.first(1)) << "\n";

    const std::vector<Chips> bets{ Chips{100}, Chips{200}, Chips{300} };
    std::cout << "Sum(bets) = " << Sum(bets) << "\n";
    std::cout << "Sum(first 2 bets) = " << Sum(std::span{ bets }.first(2)) << "\n";

    // 2. std::vector<std::unique_ptr<BasePlayer>>:
    //    в одном контейнере лежат объекты базового и производного классов
    std::cout << "\n--- 2. vector of unique_ptr<BasePlayer> ---\n";
    PlayerTable<HumanPlayer> humans{ "Humans" };
    humans.Add(std::make_unique<HumanPlayer>("Ivan", 500));
    humans.Add(std::make_unique<HumanPlayer>("Petr", 0));

    PlayerTable<BotPlayer> bots{ "Bots" };
    auto bot = std::make_unique<BotPlayer>("Alpha", 1000, "Tight");
    bot->SetStrategy(std::make_unique<AggressiveStrategy>());
    bots.Add(std::move(bot));

    PlayerTable<BasePlayer> all{ "Main table", 500 };
    all.TakeAll(humans);
    all.TakeAll(bots);

    std::cout << "all.Size() = " << all.Size() << "\n";
    std::cout << "humans after TakeAll = " << humans.Size() << "\n";
    std::cout << "bots after TakeAll   = " << bots.Size() << "\n";
    std::cout << "Players through BasePlayer&:\n";
    std::ranges::for_each(all.Players(), [](const auto& player) {
        std::cout << "  " << *player << "\n";
    });

    // 3. std::list: лист ожидания
    std::cout << "\n--- 3. list: waitlist ---\n";
    all.AddToWaitlist("Sidorova");
    all.AddToWaitlist("Kozlov");
    all.AddToWaitlist("Petrov");

    std::cout << "IsWaiting(Petrov) = " << all.IsWaiting("Petrov") << "\n";

    all.SortWaitlist();
    std::cout << "Waitlist after sort: ";
    std::ranges::for_each(all.Waitlist(), [](const std::string& name) {
        std::cout << name << " ";
    });
    std::cout << "\n";

    std::cout << "Remove Kozlov = " << all.RemoveFromWaitlist("Kozlov") << "\n";
    std::cout << "Remove Kozlov again = " << all.RemoveFromWaitlist("Kozlov") << "\n";
    std::cout << "Waitlist size = " << all.WaitlistSize() << "\n";

    std::vector<std::string> waiting;
    std::ranges::copy(all.Waitlist(), std::back_inserter(waiting));
    std::cout << "Waitlist copied with std::copy: " << waiting.size() << "\n";

    // 4. std::map: выигрыши по имени игрока
    std::cout << "\n--- 4. map: winnings ---\n";
    all.AddWinnings("Ivan", Chips{ 150 });
    all.AddWinnings("Alpha", Chips{ 300 });
    all.AddWinnings("Ivan", Chips{ 50 });

    std::cout << "Ivan winnings   = " << all.WinningsOf("Ivan") << "\n";
    std::cout << "Kozlov winnings = " << all.WinningsOf("Kozlov") << "\n";
    std::cout << "Has Kozlov winnings = " << all.HasWinnings("Kozlov") << "\n";

    std::ranges::for_each(all.Winnings(), [](const auto& entry) {
        std::cout << entry.first << ": " << entry.second << "\n";
    });

    // 5. Алгоритмы
    std::cout << "\n--- 5. Algorithms ---\n";
    std::cout << "all.Size() = " << all.Size() << "\n";
    std::cout << "all.TotalStack() = " << all.TotalStack() << "\n";
    std::cout << "AnyBusted() = " << all.AnyBusted() << "\n";

    if (auto* byName = all.Find("Petr"))
    {
        std::cout << "Find Petr: " << *byName << "\n";
    }
    if (auto* alpha = all.Find("Alpha"))
    {
        const int alphaId = alpha->GetId();
        if (auto* byId = all.Find(alphaId))
        {
            std::cout << "Find by id " << alphaId << ": " << *byId << "\n";
        }
    }

    if (auto* richest = all.PlayerWithMaxStack())
    {
        std::cout << "Max stack: " << *richest << "\n";
    }
    if (auto* poorest = all.PlayerWithMinStack())
    {
        std::cout << "Min stack: " << *poorest << "\n";
    }

    std::cout << "CountAboveBigBlind() = " << all.CountAboveBigBlind() << "\n";

    std::cout << "Names: ";
    std::ranges::for_each(all.Names(), [](const std::string& name) {
        std::cout << name << " ";
    });
    std::cout << "\n";

    std::cout << "Stacks: ";
    std::ranges::for_each(all.Stacks(), [](Chips stack) {
        std::cout << stack << " ";
    });
    std::cout << "\n";

    {
        const auto active = all.ActivePlayers();
        std::cout << "Active players (copy_if): " << active.size() << "\n";
        std::ranges::for_each(active, [](const BasePlayer* player) {
            std::cout << "  " << *player << "\n";
        });
    }

    {
        std::cout << "Rich names (>500): ";
        auto richNames = all.Players()
            | std::views::filter([](const auto& player) {
                return player->GetStack() > 500;
            })
            | std::views::transform([](const auto& player) {
                return std::string{ player->GetName() };
            });

        std::ranges::for_each(richNames, [](const std::string& name) {
            std::cout << name << " ";
        });
        std::cout << "\n";
    }

    all.SortByStackDescending();
    std::cout << "After sort by stack desc: ";
    std::ranges::for_each(all.Players(), [](const auto& player) {
        std::cout << *player << " | ";
    });
    std::cout << "\n";

    const auto removed = all.RemoveBusted();
    std::cout << "Removed busted: " << removed << "\n";
    std::cout << "all.Size() after removal = " << all.Size() << "\n";
    std::cout << "AnyBusted() after removal = " << all.AnyBusted() << "\n";

    // 6. std::variant + std::visit
    std::cout << "\n--- 6. std::variant: player decisions ---\n";
    const std::vector<PlayerDecision> decisions{
        FoldAction{},
        CheckAction{},
        CallAction{},
        RaiseAction{ Chips{ 200 } },
        AllInAction{ Chips{ 1000 } },
    };

    std::ranges::for_each(decisions, [](const PlayerDecision& decision) {
        std::cout << DescribeDecision(decision) << "\n";
    });

    std::cout << "Total amount = " << TotalAmount(decisions) << "\n";

    PlayerDecision changing = FoldAction{};
    std::cout << "Before: " << DescribeDecision(changing) << "\n";
    changing = RaiseAction{ Chips{ 300 } };
    std::cout << "After:  " << DescribeDecision(changing) << "\n";

    if (const auto* raise = std::get_if<RaiseAction>(&decisions[3]))
    {
        std::cout << "get_if amount = " << raise->amount << "\n";
    }

    // 7. Захваты лямбд: по значению, по ссылке, [this]
    std::cout << "\n--- 7. Lambda captures ---\n";
    int threshold = 500;

    const auto byValue = [threshold](const BasePlayer& player) {
        return player.GetStack() > threshold;
    };
    const auto byReference = [&threshold](const BasePlayer& player) {
        return player.GetStack() > threshold;
    };

    std::cout << "threshold = " << threshold << "\n";
    std::cout << "by value:     " << std::ranges::count_if(all.Players(),
        [&byValue](const auto& player) {
            return byValue(*player);
        }) << "\n";
    std::cout << "by reference: " << std::ranges::count_if(all.Players(),
        [&byReference](const auto& player) {
            return byReference(*player);
        }) << "\n";

    threshold = 100;
    std::cout << "threshold changed to " << threshold << "\n";
    std::cout << "by value:     " << std::ranges::count_if(all.Players(),
        [&byValue](const auto& player) {
            return byValue(*player);
        }) << "\n";
    std::cout << "by reference: " << std::ranges::count_if(all.Players(),
        [&byReference](const auto& player) {
            return byReference(*player);
        }) << "\n";

    std::cout << "CountAboveBigBlind() with [this] = "
              << all.CountAboveBigBlind() << "\n";

    int counter = 0;
    auto mutableCopy = [counter]() mutable {
        return ++counter;
    };
    std::cout << "mutable copy call = " << mutableCopy()
              << ", outer counter = " << counter << "\n";

    // 8. std::function в поле
    std::cout << "\n--- 8. std::function in a field ---\n";
    BetPolicy policy{ [](Chips currentBet, int stack) {
        return std::min(currentBet * 2, Chips{ stack });
    } };

    std::cout << "aggressive policy:   "
              << policy.Decide(Chips{ 100 }, 1000) << "\n";

    policy.SetRule([](Chips currentBet, int) {
        return currentBet;
    });
    std::cout << "passive policy:      "
              << policy.Decide(Chips{ 100 }, 1000) << "\n";

    const AggressiveStrategy aggressive;
    const PassiveStrategy passive;
    std::cout << "AggressiveStrategy:  "
              << aggressive.CalculateBet(100, 1000) << "\n";
    std::cout << "PassiveStrategy:     "
              << passive.CalculateBet(100, 1000) << "\n";

    // 9. Обобщённая лямбда
    std::cout << "\n--- 9. Generic lambda ---\n";
    auto printAll = [](const auto& container) {
        std::ranges::for_each(container, [](const auto& element) {
            std::cout << element << "; ";
        });
        std::cout << "\n";
    };

    printAll(BLINDS);        // std::array<Chips, 2>
    printAll(all.Waitlist()); // std::list<std::string>
    printAll(all.Names());    // std::vector<std::string>
    printAll(all.Stacks());   // std::vector<Chips>

    return 0;
}
