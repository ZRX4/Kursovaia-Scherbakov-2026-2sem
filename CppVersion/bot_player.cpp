#include "bot_player.hpp"

#include "poker_exceptions.hpp"
#include "table.hpp"

#include <iostream>

BotPlayer::BotPlayer(std::string_view name, int stack, std::string_view strategy)
    : BasePlayer{ name, stack }
    , m_strategyName{ strategy }
{
}

BotPlayer::BotPlayer(const BotPlayer& other)
    : BasePlayer{ other }
    , m_strategyName{ other.m_strategyName }
{
}

BotPlayer& BotPlayer::operator=(const BotPlayer& other)
{
    if (this != &other)
    {
        BasePlayer::operator=(other);
        m_strategyName = other.m_strategyName;
    }
    return *this;
}

BotPlayer::~BotPlayer() = default;

std::string BotPlayer::Describe() const
{
    return std::string(GetName()) + " [" + std::to_string(GetStack())
        + "] [Strategy:" + m_strategyName + "] (Bot)";
}

std::string BotPlayer::DecideAction() const
{
    return m_strategy ? "bet" : "fold";
}

std::unique_ptr<BasePlayer> BotPlayer::Clone() const
{
    return std::make_unique<BotPlayer>(*this);
}

poker::Action BotPlayer::ChooseAction(const poker::Table& table) const
{
    if (m_strategy)
    {
        return m_strategy->ChooseAction(*this, table);
    }
    return poker::Action{ poker::ActionType::Fold, 0 };
}

void BotPlayer::MakeBet(int amount)
{
    if (amount > GetStack())
    {
        throw InsufficientFundsException(amount, GetStack());
    }
    std::cout << "[" << GetName() << "] (Bot) ставит " << amount << " фишек.\n";
}

void BotPlayer::Fold()
{
    std::cout << "[" << GetName() << "] (Bot) пасует.\n";
}
