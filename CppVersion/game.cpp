#include "game.hpp"

#include "betting_strategies.hpp"
#include "bot_player.hpp"
#include "human_player.hpp"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iostream>
#include <limits>
#include <memory>
#include <thread>
#include <vector>

namespace poker {

    namespace {

        bool IsYes(std::string value)
        {
            for (char& ch : value)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            return value == "y" || value == "yes" || value == "д" || value == "да";
        }

    } // namespace

    Game::Game()
        : m_table{ 50, 100 }
    {
    }

    void Game::Log(const std::string& message)
    {
        if (message.empty()) return;
        m_log.push_back(message);
        while (m_log.size() > 4)
        {
            m_log.erase(m_log.begin());
        }
    }

    void Game::Draw(bool revealAll, int timerSeat, int timer, const std::string& prompt)
    {
        m_ui.Draw(m_table, m_log, revealAll, timerSeat, timer, prompt);
    }

    void Game::SetupPlayers(int startingStack)
    {
        m_table.ClearPlayers();
        m_table.AddPlayer(std::make_unique<HumanPlayer>("Вы", startingStack));

        m_table.AddPlayer(std::make_unique<BotPlayer>("Бот-Агрессор", startingStack, "Aggressive"));
        m_table.GetPlayer(m_table.PlayerCount() - 1)->SetStrategy(std::make_unique<AggressiveStrategy>());

        m_table.AddPlayer(std::make_unique<BotPlayer>("Бот-Пассив", startingStack, "Passive"));
        m_table.GetPlayer(m_table.PlayerCount() - 1)->SetStrategy(std::make_unique<PassiveStrategy>());

        m_table.AddPlayer(std::make_unique<BotPlayer>("Бот-Агрессор-2", startingStack, "Aggressive"));
        m_table.GetPlayer(m_table.PlayerCount() - 1)->SetStrategy(std::make_unique<AggressiveStrategy>());

        m_table.AddPlayer(std::make_unique<BotPlayer>("Бот-Пассив-2", startingStack, "Passive"));
        m_table.GetPlayer(m_table.PlayerCount() - 1)->SetStrategy(std::make_unique<PassiveStrategy>());
    }

    int Game::AskStartingStack()
    {
        while (true)
        {
            m_ui.DrawMenu(
                "Главное меню: сумма захода",
                {
                    "Введите стартовый стек (минимум 100, максимум 1 000 000).",
                    "Одинаковый стек получают и вы, и боты.",
                    "Например: 1000"
                },
                "Стартовый стек > ");

            int stack = 0;
            if (!(std::cin >> stack))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return -1;
            }
            if (stack >= 100 && stack <= 1000000)
            {
                return stack;
            }
        }
    }

    void Game::Run()
    {
        m_ui.Initialize();

        while (true)
        {
            std::vector<std::string> lines{
                "1. Начать игру",
                "2. Выход",
                ""
            };
            if (!m_menuMessage.empty())
            {
                lines.push_back(m_menuMessage);
                lines.push_back("");
            }
            lines.push_back("Блайнды: 50 / 100. Пять игроков: вы и четыре бота.");
            lines.push_back("Сумма захода выбирается перед началом игры.");

            m_ui.DrawMenu("Спортивный Техасский Холдем", lines,
                "Выберите пункт > ");

            int choice = 0;
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }

            if (choice == 2)
            {
                break;
            }
            if (choice != 1)
            {
                continue;
            }

            m_menuMessage.clear();
            const int startingStack = AskStartingStack();
            if (startingStack < 0)
            {
                break;
            }

            RunSession(startingStack);
        }

        m_ui.DrawMenu("До свидания!", {}, "");
    }

    void Game::RunSession(int startingStack)
    {
        SetupPlayers(startingStack);

        m_handNumber = 0;
        m_dealerIndex = -1;
        m_log.clear();

        Log("=== Спортивный Техасский Холдем ===");
        Log("Стартовый стек: " + std::to_string(startingStack)
            + "  Блайнды: " + std::to_string(m_table.GetSmallBlind())
            + " / " + std::to_string(m_table.GetBigBlind()));
        Draw();

        while (true)
        {
            if (m_table.PlayersWithChips() < 2)
            {
                m_menuMessage = "Недостаточно игроков с фишками. Возврат в главное меню.";
                break;
            }

            const int nextDealer = m_table.NextSeatWithChips(m_dealerIndex);
            if (nextDealer < 0)
            {
                m_menuMessage = "Нет активного дилера. Возврат в главное меню.";
                break;
            }
            m_dealerIndex = nextDealer;

            PlayHand();

            BasePlayer* human = nullptr;
            for (int i = 0; i < m_table.PlayerCount(); ++i)
            {
                if (m_table.GetPlayer(i) && m_table.GetPlayer(i)->IsHuman())
                {
                    human = m_table.GetPlayer(i);
                    break;
                }
            }

            if (!human || human->GetStack() <= 0)
            {
                m_menuMessage = "Вы проиграли все фишки.";
                WaitForMainMenu();
                break;
            }

            if (m_table.PlayersWithChips() < 2)
            {
                m_menuMessage = "Все соперники выбыли. Вы победили!";
                WaitForMainMenu();
                break;
            }

            if (!ContinueSession())
            {
                m_menuMessage = "Вы вышли из-за стола. Возврат в главное меню.";
                break;
            }
        }
    }

    void Game::PlayHand()
    {
        ++m_handNumber;
        Log("=== Раздача #" + std::to_string(m_handNumber) + " ===");

        m_table.StartHand(m_dealerIndex);
        Draw();

        PlayBettingRound();

        if (m_table.AliveCount() > 1)
        {
            m_table.StartFlop();
            Draw();
            PlayBettingRound();
        }

        if (m_table.AliveCount() > 1)
        {
            m_table.StartTurn();
            Draw();
            PlayBettingRound();
        }

        if (m_table.AliveCount() > 1)
        {
            m_table.StartRiver();
            Draw();
            PlayBettingRound();
        }

        FinalizeHand();
        Draw(m_table.AliveCount() > 1);
    }

    void Game::PlayBettingRound()
    {
        while (m_table.AliveCount() > 1 && !m_table.IsBettingRoundComplete())
        {
            int seat = m_table.GetCurrentActor();
            if (seat < 0)
            {
                seat = m_table.NextActorAfter(m_table.GetDealerIndex());
                if (seat < 0) break;
                m_table.SetCurrentActor(seat);
            }

            BasePlayer* player = m_table.GetPlayer(seat);
            if (!player) break;

            if (player->IsHuman())
            {
                Draw(false, -1, -1, "Ваш ход > ");
            }
            else
            {
                for (int remaining = 5; remaining >= 1; --remaining)
                {
                    Draw(false, seat, remaining,
                        "Ход бота " + std::string(player->GetName())
                        + ": " + std::to_string(remaining) + " с");
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            }

            Action action = player->ChooseAction(m_table);
            std::string error;

            if (!ValidateAction(seat, action, error))
            {
                Log("Действие отклонено: " + error);

                if (!player->IsHuman())
                {
                    const int toCall =
                        m_table.GetCurrentBet() - player->GetCurrentBetInRound();
                    action = toCall == 0
                        ? Action{ ActionType::Check, 0 }
                        : Action{ ActionType::Fold, 0 };
                }
                else
                {
                    continue;
                }
            }

            ApplyAction(seat, action);

            if (m_table.AliveCount() <= 1 || m_table.IsBettingRoundComplete())
            {
                m_table.SetCurrentActor(-1);
                break;
            }

            const int next = m_table.NextActorAfter(seat);
            m_table.SetCurrentActor(next);
            if (next < 0)
            {
                break;
            }
            // Следующая итерация сама нарисует нового текущего игрока
            // (зелёная метка, таймер бота или строка ввода).
        }
    }

    bool Game::ValidateAction(int seat, const Action& action, std::string& error) const
    {
        const BasePlayer* player = m_table.GetPlayer(seat);
        if (!player)
        {
            error = "нет такого игрока";
            return false;
        }
        if (!player->IsInHand() || player->HasFolded())
        {
            error = "игрок не участвует в раздаче";
            return false;
        }
        if (player->IsAllIn())
        {
            error = "игрок уже сделал олл-ин";
            return false;
        }

        const int toCall =
            m_table.GetCurrentBet() - player->GetCurrentBetInRound();

        switch (action.type)
        {
        case ActionType::Fold:
            return true;

        case ActionType::Check:
            if (toCall != 0)
            {
                error = "чек невозможен: нужно уравнять ставку";
                return false;
            }
            return true;

        case ActionType::Call:
            if (toCall <= 0)
            {
                error = "колл невозможен: ставки уже уравнены";
                return false;
            }
            if (player->GetStack() <= 0)
            {
                error = "у игрока нет фишек";
                return false;
            }
            return true;

        case ActionType::Raise:
        {
            const int minTarget = m_table.GetCurrentBet() + m_table.GetMinRaise();
            if (action.amount <= m_table.GetCurrentBet())
            {
                error = "рейз должен быть больше текущей ставки";
                return false;
            }
            if (action.amount < minTarget)
            {
                error = "минимальный рейз: " + std::to_string(minTarget);
                return false;
            }
            const int need = action.amount - player->GetCurrentBetInRound();
            if (need <= 0 || need > player->GetStack())
            {
                error = "недостаточно фишек для рейза";
                return false;
            }
            return true;
        }

        case ActionType::AllIn:
            if (player->GetStack() <= 0)
            {
                error = "у игрока нет фишек";
                return false;
            }
            return true;

        case ActionType::Invalid:
            error = "неизвестная команда";
            return false;
        }

        error = "неизвестное действие";
        return false;
    }

    void Game::ResetOthersActed(int actorSeat)
    {
        for (int i = 0; i < m_table.PlayerCount(); ++i)
        {
            BasePlayer* player = m_table.GetPlayer(i);
            if (i == actorSeat || !player) continue;
            if (player->IsInHand() && !player->HasFolded() && !player->IsAllIn())
            {
                player->SetActed(false);
            }
        }
    }

    void Game::ApplyAction(int seat, const Action& action)
    {
        BasePlayer* player = m_table.GetPlayer(seat);
        if (!player) return;

        const int toCall =
            m_table.GetCurrentBet() - player->GetCurrentBetInRound();
        const int previousBet = m_table.GetCurrentBet();

        switch (action.type)
        {
        case ActionType::Fold:
            player->SetFolded(true);
            player->SetActed(true);
            Log("[" + std::string(player->GetName()) + "] фолд");
            break;

        case ActionType::Check:
            player->SetActed(true);
            Log("[" + std::string(player->GetName()) + "] чек");
            break;

        case ActionType::Call:
        {
            const int amount = std::min(toCall, player->GetStack());
            const int paid = m_table.PutChips(seat, amount);
            player->SetActed(true);
            std::string text = "[" + std::string(player->GetName()) + "] колл "
                + std::to_string(paid);
            if (paid < toCall) text += " (олл-ин)";
            Log(text);
            break;
        }

        case ActionType::Raise:
        {
            const int add = action.amount - player->GetCurrentBetInRound();
            m_table.PutChips(seat, add);
            m_table.SetCurrentBet(action.amount);
            m_table.SetMinRaise(action.amount - previousBet);
            m_table.IncrementRaiseCount();
            player->SetActed(true);
            ResetOthersActed(seat);
            Log("[" + std::string(player->GetName()) + "] рейз до "
                + std::to_string(action.amount));
            break;
        }

        case ActionType::AllIn:
        {
            const int oldPlayerBet = player->GetCurrentBetInRound();
            const int add = player->GetStack();
            const int newTotal = oldPlayerBet + add;
            m_table.PutChips(seat, add);
            player->SetActed(true);

            if (newTotal > previousBet)
            {
                const int raiseSize = newTotal - previousBet;
                m_table.SetCurrentBet(newTotal);
                if (raiseSize >= m_table.GetMinRaise())
                {
                    m_table.SetMinRaise(raiseSize);
                }
                m_table.IncrementRaiseCount();
                ResetOthersActed(seat);
            }

            Log("[" + std::string(player->GetName()) + "] олл-ин "
                + std::to_string(newTotal));
            break;
        }

        case ActionType::Invalid:
            break;
        }
    }

    void Game::FinalizeHand()
    {
        const int count = m_table.PlayerCount();

        for (int i = 0; i < count; ++i)
        {
            int maxOther = 0;
            for (int j = 0; j < count; ++j)
            {
                if (j == i) continue;
                maxOther = std::max(maxOther, m_table.Contribution(j));
            }
            const int contribution = m_table.Contribution(i);
            if (contribution > maxOther)
            {
                const int excess = contribution - maxOther;
                m_table.RefundUncalled(i, excess);
                if (BasePlayer* player = m_table.GetPlayer(i))
                {
                    Log("Возврат " + std::to_string(excess)
                        + " фишек: " + std::string(player->GetName()));
                }
            }
        }

        const int alive = m_table.AliveCount();

        if (alive == 1)
        {
            BasePlayer* winner = nullptr;
            for (int i = 0; i < count; ++i)
            {
                BasePlayer* player = m_table.GetPlayer(i);
                if (player && player->IsInHand() && !player->HasFolded())
                {
                    winner = player;
                    break;
                }
            }
            if (winner)
            {
                const int pot = m_table.Pot();
                winner->AddChips(pot);
                Log(std::string(winner->GetName()) + " забирает банк "
                    + std::to_string(pot) + " без вскрытия.");
            }
            return;
        }

        if (alive <= 0)
        {
            return;
        }

        std::vector<Combination> combinations(static_cast<std::size_t>(count));
        std::vector<bool> active(static_cast<std::size_t>(count), false);

        for (int i = 0; i < count; ++i)
        {
            BasePlayer* player = m_table.GetPlayer(i);
            if (!player || !player->IsInHand() || player->HasFolded())
            {
                continue;
            }
            active[static_cast<std::size_t>(i)] = true;
            combinations[static_cast<std::size_t>(i)] =
                player->GetHand().FindBestCombination(m_table.GetCommunityCards());
        }

        const std::vector<SidePot> pots = m_table.GetBank().BuildSidePots(active);

        for (std::size_t potIndex = 0; potIndex < pots.size(); ++potIndex)
        {
            const SidePot& pot = pots[potIndex];
            if (pot.eligible.empty()) continue;

            int bestSeat = pot.eligible.front();
            for (int seat : pot.eligible)
            {
                if (combinations[static_cast<std::size_t>(seat)]
                        .Compare(combinations[static_cast<std::size_t>(bestSeat)]) > 0)
                {
                    bestSeat = seat;
                }
            }

            std::vector<int> winners;
            for (int seat : pot.eligible)
            {
                if (combinations[static_cast<std::size_t>(seat)]
                        .Compare(combinations[static_cast<std::size_t>(bestSeat)]) == 0)
                {
                    winners.push_back(seat);
                }
            }

            const int share = pot.amount / static_cast<int>(winners.size());
            const int remainder = pot.amount % static_cast<int>(winners.size());

            for (std::size_t w = 0; w < winners.size(); ++w)
            {
                const int seat = winners[w];
                const int prize = share + (static_cast<int>(w) < remainder ? 1 : 0);
                BasePlayer* player = m_table.GetPlayer(seat);
                if (player)
                {
                    player->AddChips(prize);
                    Log("Банк " + std::to_string(potIndex + 1) + " ("
                        + std::to_string(pot.amount) + "): "
                        + std::string(player->GetName()) + " +"
                        + std::to_string(prize));
                }
            }
        }
    }

    bool Game::ContinueSession()
    {
        Draw(m_table.AliveCount() > 1, -1, -1, "Следующая раздача? (y/n) > ");

        std::string answer;
        if (!(std::cin >> answer)) return false;
        return IsYes(answer);
    }

    void Game::WaitForMainMenu()
    {
        while (true)
        {
            m_ui.DrawMenu(
                "Игра завершена",
                {
                    m_menuMessage,
                    "",
                    "1. Перейти в главное меню"
                },
                "Нажмите 1 > ");

            int choice = 0;
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return;
            }
            if (choice == 1)
            {
                return;
            }
        }
    }

} // namespace poker
