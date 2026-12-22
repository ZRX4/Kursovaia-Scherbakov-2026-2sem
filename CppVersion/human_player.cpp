#include "human_player.hpp"

#include "poker_exceptions.hpp"
#include "table.hpp"

#include <cctype>
#include <iostream>
#include <limits>
#include <string>

namespace {

    std::string ToLower(std::string value)
    {
        for (char& ch : value)
        {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return value;
    }

} // namespace

HumanPlayer::HumanPlayer(std::string_view name, int stack)
    : BasePlayer{ name, stack }
{
}

HumanPlayer::HumanPlayer(const HumanPlayer& other)
    : BasePlayer{ other }
{
}

HumanPlayer& HumanPlayer::operator=(const HumanPlayer& other)
{
    if (this != &other)
    {
        BasePlayer::operator=(other);
    }
    return *this;
}

HumanPlayer::~HumanPlayer() = default;

std::string HumanPlayer::Describe() const
{
    return std::string(GetName()) + " [" + std::to_string(GetStack()) + "] (Human)";
}

std::string HumanPlayer::DecideAction() const
{
    return "call";
}

std::unique_ptr<BasePlayer> HumanPlayer::Clone() const
{
    return std::make_unique<HumanPlayer>(*this);
}

poker::Action HumanPlayer::ChooseAction(const poker::Table&) const
{
    std::string command;
    if (!(std::cin >> command))
    {
        std::cin.clear();
        return poker::Action{ poker::ActionType::Invalid, 0 };
    }

    command = ToLower(command);

    if (command == "fold") return poker::Action{ poker::ActionType::Fold, 0 };
    if (command == "check") return poker::Action{ poker::ActionType::Check, 0 };
    if (command == "call") return poker::Action{ poker::ActionType::Call, 0 };
    if (command == "allin" || command == "all-in")
    {
        return poker::Action{ poker::ActionType::AllIn, 0 };
    }
    if (command == "raise")
    {
        int amount = 0;
        if (std::cin >> amount)
        {
            return poker::Action{ poker::ActionType::Raise, amount };
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return poker::Action{ poker::ActionType::Invalid, 0 };
    }

    return poker::Action{ poker::ActionType::Invalid, 0 };
}

void HumanPlayer::MakeBet(int amount)
{
    if (amount > GetStack())
    {
        throw InsufficientFundsException(amount, GetStack());
    }
    std::cout << "[" << GetName() << "] (Human) ставит " << amount << " фишек.\n";
}

void HumanPlayer::Fold()
{
    std::cout << "[" << GetName() << "] (Human) пасует.\n";
}
