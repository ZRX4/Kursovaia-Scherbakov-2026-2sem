#include "human_player.hpp"
#include "bot_player.hpp"
#include "betting_strategies.hpp"
#include "chips.hpp"
#include "player_table.hpp"
#include "statistics.hpp"

#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

int main()
{
    std::cout << "=== Lab 6: static polymorphism ===\n\n";

    // 1. Chips: операторы
    std::cout << "--- 1. Chips: operators ---\n";
    Chips bigBlind{ 100 };
    Chips smallBlind{ 50 };

    Chips pot = smallBlind + bigBlind;
    pot += Chips{ 150 };

    std::cout << "bigBlind = " << bigBlind << "\n";
    std::cout << "smallBlind = " << smallBlind << "\n";
    std::cout << "pot = smallBlind + bigBlind = " << pot << "\n";

    std::cout << std::boolalpha;
    std::cout << "smallBlind < bigBlind: " << (smallBlind < bigBlind) << "\n";
    std::cout << "bigBlind == Chips{100}: " << (bigBlind == Chips{ 100 }) << "\n";
    std::cout << std::noboolalpha;

    std::cout << "bigBlind * 3 = " << (bigBlind * 3) << "\n";
    std::cout << "3 * bigBlind = " << (3 * bigBlind) << "\n\n";

    // 2. PlayerTable: шаблонный класс и перегрузка Find
    std::cout << "--- 2. PlayerTable: class template ---\n";
    PlayerTable<HumanPlayer> humans{ "Humans" };
    humans.Add(std::make_unique<HumanPlayer>("Ivan", 500));

    PlayerTable<BotPlayer> bots{ "Bots" };
    auto bot = std::make_unique<BotPlayer>("Alpha", 1000, "Tight");
    bot->SetStrategy(std::make_unique<AggressiveStrategy>());
    bots.Add(std::move(bot));

    std::cout << "humans.Size() = " << humans.Size() << "\n";
    std::cout << "bots.Size() = " << bots.Size() << "\n";
    std::cout << "humans.TotalStack() = " << humans.TotalStack() << "\n";

    if (auto* byName = humans.Find("Ivan"))
    {
        std::cout << "Find by name: " << *byName << "\n";
    }

    const int ivanId = humans[0].GetId();
    if (auto* byId = humans.Find(ivanId))
    {
        std::cout << "Find by id " << ivanId << ": " << *byId << "\n";
    }
    std::cout << "\n";

    // 3. TakeAll и вывод через BasePlayer&
    std::cout << "--- 3. TakeAll and BasePlayer& output ---\n";
    PlayerTable<BasePlayer> all{ "All players" };
    all.TakeAll(humans);
    all.TakeAll(bots);

    std::cout << "all.Size() = " << all.Size() << "\n";
    std::cout << "humans.Size() = " << humans.Size() << "\n";
    std::cout << "bots.Size() = " << bots.Size() << "\n";
    std::cout << "all.TotalStack() = " << all.TotalStack() << "\n";

    for (std::size_t i = 0; i < all.Size(); ++i)
    {
        std::cout << "all[" << i << "] = " << all[i] << "\n";
    }

    if (auto* found = all.Find("Alpha"))
    {
        std::cout << "Find Alpha: " << *found << "\n";
    }
    std::cout << "\n";

    // 4. Percent: шаблонная функция
    std::cout << "--- 4. Percent: function template ---\n";
    const auto total = all.TotalStack().GetAmount();
    const auto ivanStack = static_cast<long long>(all[0].GetStack());

    std::cout << "Percent(ivanStack, total) = "
        << Percent(ivanStack, total) << "%\n";
    std::cout << "Percent(1.5, 6.0) = "
        << Percent(1.5, 6.0) << "%\n";

    // Вызов с недопустимым типом
    // std::cout << Percent(std::string{ "3" }, std::string{ "12" }) << "\n";

    return 0;
}