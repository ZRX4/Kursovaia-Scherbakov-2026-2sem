#include "base_player.hpp"

#include <algorithm>
#include <ostream>
#include <utility>

BasePlayer::BasePlayer(std::string_view name, int stack)
    : m_nickname{ std::make_shared<std::string>(name) }
    , m_isDealer{ false }
    , m_name{ name }
    , m_id{ NextId() }
    , m_stack{ stack }
{
}

BasePlayer::BasePlayer(const BasePlayer& other)
    : m_nickname{ std::make_shared<std::string>(*other.m_nickname) }
    , m_isDealer{ other.m_isDealer }
    , m_name{ other.m_name }
    , m_id{ NextId() }
    , m_stack{ other.m_stack }
    , m_hand{ other.m_hand }
    , m_currentBetInRound{ other.m_currentBetInRound }
    , m_inHand{ other.m_inHand }
    , m_folded{ other.m_folded }
    , m_allIn{ other.m_allIn }
    , m_acted{ other.m_acted }
{
}

BasePlayer& BasePlayer::operator=(const BasePlayer& other)
{
    if (this == &other)
    {
        return *this;
    }

    m_name = other.m_name;
    m_stack = other.m_stack;
    m_isDealer = other.m_isDealer;
    m_hand = other.m_hand;
    m_currentBetInRound = other.m_currentBetInRound;
    m_inHand = other.m_inHand;
    m_folded = other.m_folded;
    m_allIn = other.m_allIn;
    m_acted = other.m_acted;
    m_nickname = std::make_shared<std::string>(*other.m_nickname);

    return *this;
}

std::string_view BasePlayer::GetName() const { return m_name; }
int BasePlayer::GetStack() const { return m_stack; }
int BasePlayer::GetId() const { return m_id; }
bool BasePlayer::IsDealer() const { return m_isDealer; }
std::shared_ptr<std::string> BasePlayer::GetNickname() const { return m_nickname; }

void BasePlayer::SitDown(BasePlayer& other) const
{
    (void)other;
}

std::string BasePlayer::Header() const
{
    return m_name + "[" + std::to_string(m_stack) + "]";
}

std::string BasePlayer::Describe() const
{
    if (m_isDealer)
    {
        return Header() + " dealer";
    }
    return Header();
}

int BasePlayer::NextId()
{
    return ++s_lastId;
}

void BasePlayer::SetStrategy(std::unique_ptr<IBettingStrategy> strategy)
{
    m_strategy = std::move(strategy);
}

BasePlayer::~BasePlayer() = default;

void BasePlayer::ResetForHand()
{
    m_hand.Clear();
    m_currentBetInRound = 0;
    m_folded = false;
    m_allIn = false;
    m_acted = false;
    m_inHand = m_stack > 0;
}

void BasePlayer::AddHoleCard(const poker::Card& card)
{
    m_hand.AddCard(card);
}

void BasePlayer::SetStack(int stack)
{
    m_stack = stack;
}

void BasePlayer::AddChips(int amount)
{
    if (amount > 0)
    {
        m_stack += amount;
    }
}

void BasePlayer::RemoveChips(int amount)
{
    if (amount > 0)
    {
        m_stack = std::max(0, m_stack - amount);
    }
}

void BasePlayer::SetInHand(bool value) { m_inHand = value; }
void BasePlayer::SetFolded(bool value) { m_folded = value; }
void BasePlayer::SetAllIn(bool value) { m_allIn = value; }
void BasePlayer::SetActed(bool value) { m_acted = value; }

void BasePlayer::SetCurrentBetInRound(int value)
{
    m_currentBetInRound = std::max(0, value);
}

void BasePlayer::AddCurrentBet(int amount)
{
    if (amount > 0)
    {
        m_currentBetInRound += amount;
    }
}

std::ostream& operator<<(std::ostream& out, const BasePlayer& player)
{
    return out << player.Describe();
}
