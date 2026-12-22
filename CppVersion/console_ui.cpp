#include "console_ui.hpp"

#include "combination.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

namespace {

    constexpr const char* RESET = "\x1b[0m";
    constexpr const char* GREEN = "\x1b[92m";
    constexpr const char* CYAN = "\x1b[96m";
    constexpr const char* DIM = "\x1b[90m";

    struct Position {
        int col;
        int row;
    };

    // 0 — человек внизу, остальные четверо — по кругу.
    constexpr Position PLAYER_POSITIONS[5]{
        { 46, 16 }, // 0: человек, низ
        { 2,  8  }, // 1: слева
        { 6,  1  }, // 2: сверху слева
        { 82, 1  }, // 3: сверху справа
        { 86, 8  }  // 4: справа
    };

    std::string MoveTo(int row, int col)
    {
        std::ostringstream out;
        out << "\x1b[" << row << ";" << col << "H";
        return out.str();
    }

    std::string PrettyCard(const poker::Card& card)
    {
        const int rankValue = static_cast<int>(card.GetRank());
        if (rankValue < 2 || rankValue > 14)
        {
            return "?";
        }

        std::string rank;
        if (rankValue >= 2 && rankValue <= 10)
        {
            rank = std::to_string(rankValue);
        }
        else
        {
            switch (card.GetRank())
            {
            case poker::Card::Rank::eJack:  rank = "J"; break;
            case poker::Card::Rank::eQueen: rank = "Q"; break;
            case poker::Card::Rank::eKing:  rank = "K"; break;
            case poker::Card::Rank::eAce:   rank = "A"; break;
            default: rank = "?"; break;
            }
        }

        switch (card.GetSuit())
        {
        case poker::Card::Suit::eHearts:   return rank + "♥";
        case poker::Card::Suit::eDiamonds: return rank + "♦";
        case poker::Card::Suit::eClubs:    return rank + "♣";
        case poker::Card::Suit::eSpades:   return rank + "♠";
        default:                           return "?";
        }
    }

    const char* StageName(poker::BettingStage stage)
    {
        switch (stage)
        {
        case poker::BettingStage::Preflop:  return "Префлоп";
        case poker::BettingStage::Flop:     return "Флоп";
        case poker::BettingStage::Turn:     return "Тёрн";
        case poker::BettingStage::River:    return "Ривер";
        case poker::BettingStage::Showdown: return "Вскрытие";
        default:                            return "?";
        }
    }

    std::string PlayerCards(const BasePlayer& player, bool revealAll)
    {
        const bool folded = player.HasFolded();
        const bool visible = player.IsHuman()
            || (revealAll && player.IsInHand() && !folded);

        std::string line = "|";
        const auto& cards = player.GetHand().Cards();

        for (std::size_t i = 0; i < 2; ++i)
        {
            if (visible && i < cards.size())
            {
                line += " " + PrettyCard(cards[i]) + " |";
            }
            else
            {
                line += " ? |";
            }
        }
        return line;
    }

    std::string PlayerCombination(const BasePlayer& player,
        const poker::Table& table,
        bool revealAll)
    {
        if (!player.IsInHand() || player.GetHand().Cards().empty())
        {
            return "—";
        }
        if (player.HasFolded() && !player.IsHuman())
        {
            return "—";
        }
        if (player.IsHuman() || revealAll)
        {
            return player.GetHand()
                .FindBestCombination(table.GetCommunityCards())
                .Describe();
        }
        return "???";
    }

    std::string PlayerTurnLabel(const BasePlayer& player, bool current,
        int timerSeat, int timer)
    {
        if (!player.IsInHand()) return "выбыл";
        if (player.HasFolded()) return "фолд";
        if (player.IsAllIn()) return "олл-ин";
        if (current)
        {
            if (timerSeat >= 0 && timer >= 0)
            {
                return "ход " + std::to_string(timer) + "с";
            }
            return "ходит";
        }
        return "ожидает";
    }

    void DrawPlayer(std::ostringstream& out, const poker::Table& table,
        int seat, bool revealAll, int timerSeat, int timer)
    {
        const BasePlayer* player = table.GetPlayer(seat);
        if (!player)
        {
            return;
        }

        const Position pos = PLAYER_POSITIONS[seat];
        const bool current = table.GetCurrentActor() == seat || timerSeat == seat;

        if (current)
        {
            out << MoveTo(pos.row, std::max(1, pos.col - 2))
                << GREEN << "▶" << RESET;
        }
        else
        {
            out << MoveTo(pos.row, std::max(1, pos.col - 2)) << " ";
        }

        out << MoveTo(pos.row, pos.col)
            << PlayerCards(*player, revealAll);

        const std::string stackBet = "Стек: " + std::to_string(player->GetStack())
            + "  Ставка: " + std::to_string(player->GetCurrentBetInRound());
        out << MoveTo(pos.row + 1, pos.col) << stackBet;

        const std::string turn = PlayerTurnLabel(*player, current, timerSeat, timer);
        std::string nameTurn = std::string("Имя: ") + std::string(player->GetName());
        if (seat == table.GetDealerIndex())
        {
            nameTurn += " (D)";
        }
        nameTurn += "  ";
        if (current)
        {
            nameTurn += std::string(GREEN) + "Ход: " + turn + RESET;
        }
        else
        {
            nameTurn += "Ход: " + turn;
        }
        out << MoveTo(pos.row + 2, pos.col) << nameTurn;

        const std::string combination = PlayerCombination(*player, table, revealAll);
        out << MoveTo(pos.row + 3, pos.col)
            << "Комбинация: " << combination;
    }

} // namespace

void ConsoleUI::Initialize()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(handle, &mode))
    {
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
    std::cout << "\x1b[?25h";
    std::cout.flush();
}

void ConsoleUI::Draw(const poker::Table& table,
    const std::vector<std::string>& log,
    bool revealAll,
    int timerSeat,
    int timer,
    const std::string& prompt)
{
    std::ostringstream out;
    out << "\x1b[2J\x1b[H"; // очистить экран и поставить курсор в начало

    const int playerCount = std::min(table.PlayerCount(), 5);
    for (int seat = 0; seat < playerCount; ++seat)
    {
        DrawPlayer(out, table, seat, revealAll, timerSeat, timer);
    }

    // Стол: рамка из |, _ и -, внутри — банк, этап и общие карты.
    const std::string topBorder =
        " ." + std::string(43, '_') + ". ";
    const std::string bottomBorder =
        " '" + std::string(43, '-') + "' ";
    out << MoveTo(6, 37) << DIM << topBorder << RESET;
    for (int row = 7; row <= 12; ++row)
    {
        out << MoveTo(row, 37) << DIM << "|" << RESET;
        out << MoveTo(row, 83) << DIM << "|" << RESET;
    }
    out << MoveTo(13, 37) << DIM << bottomBorder << RESET;

    out << MoveTo(7, 40) << "Банк: " << table.Pot()
        << "  Ставка: " << table.GetCurrentBet()
        << "  Этап: " << StageName(table.GetStage());

    std::string board = "|";
    const auto& community = table.GetCommunityCards();
    for (int i = 0; i < 5; ++i)
    {
        if (i < static_cast<int>(community.size()))
        {
            board += " " + PrettyCard(community[static_cast<std::size_t>(i)]) + " |";
        }
        else
        {
            board += " ? |";
        }
    }
    out << MoveTo(9, 40) << CYAN << board << RESET;
    out << MoveTo(10, 40) << DIM << "Общие карты" << RESET;

    // Последние сообщения и строка ввода — внизу, без прокрутки экрана.
    const int start = std::max(0, static_cast<int>(log.size()) - 4);
    for (int row = 0; row < 4; ++row)
    {
        out << MoveTo(21 + row, 1) << "\x1b[K";
        const int index = start + row;
        if (index < static_cast<int>(log.size()))
        {
            out << log[static_cast<std::size_t>(index)];
        }
    }

    out << MoveTo(25, 1) << "\x1b[K"
        << DIM << "Команды: fold | check | call | raise <итоговая ставка раунда> | allin"
        << RESET;
    out << MoveTo(26, 1) << "\x1b[K";
    if (!prompt.empty())
    {
        out << prompt;
    }

    std::cout << out.str();
    std::cout.flush();
}

void ConsoleUI::DrawMenu(const std::string& title,
    const std::vector<std::string>& lines,
    const std::string& prompt)
{
    std::ostringstream out;
    out << "\x1b[2J\x1b[H";
    out << MoveTo(7, 42) << CYAN << title << RESET;
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        out << MoveTo(11 + static_cast<int>(i), 34) << lines[i];
    }
    out << MoveTo(26, 1) << "\x1b[K";
    if (!prompt.empty())
    {
        out << prompt;
    }
    std::cout << out.str();
    std::cout.flush();
}
