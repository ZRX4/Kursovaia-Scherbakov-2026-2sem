#pragma once

#include "hand.hpp"
#include "i_betting_strategy.hpp"
#include "poker_action.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace poker {
    class Table;
}

class BasePlayer
{
public:
    BasePlayer(std::string_view name, int stack);
    BasePlayer(const BasePlayer& other);
    BasePlayer& operator=(const BasePlayer& other);

    BasePlayer(BasePlayer&&) noexcept = default;
    BasePlayer& operator=(BasePlayer&&) noexcept = default;

    virtual ~BasePlayer() noexcept;

    void SitDown(BasePlayer& other) const;
    void SetStrategy(std::unique_ptr<IBettingStrategy> strategy);

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] int GetStack() const;
    [[nodiscard]] int GetId() const;
    [[nodiscard]] bool IsDealer() const;
    [[nodiscard]] std::shared_ptr<std::string> GetNickname() const;

    virtual std::string Describe() const;
    virtual std::string DecideAction() const = 0;
    virtual std::unique_ptr<BasePlayer> Clone() const = 0;

    virtual poker::Action ChooseAction(const poker::Table& table) const = 0;
    virtual bool IsHuman() const { return false; }

    static int NextId();

    // Состояние игрока в текущей раздаче
    void ResetForHand();
    void AddHoleCard(const poker::Card& card);
    [[nodiscard]] const poker::Hand& GetHand() const { return m_hand; }
    [[nodiscard]] poker::Hand& GetHand() { return m_hand; }

    void SetStack(int stack);
    void AddChips(int amount);
    void RemoveChips(int amount);

    void SetInHand(bool value);
    [[nodiscard]] bool IsInHand() const { return m_inHand; }

    void SetFolded(bool value);
    [[nodiscard]] bool HasFolded() const { return m_folded; }

    void SetAllIn(bool value);
    [[nodiscard]] bool IsAllIn() const { return m_allIn; }

    void SetActed(bool value);
    [[nodiscard]] bool HasActed() const { return m_acted; }

    void SetCurrentBetInRound(int value);
    void AddCurrentBet(int amount);
    [[nodiscard]] int GetCurrentBetInRound() const { return m_currentBetInRound; }

private:
    std::shared_ptr<std::string> m_nickname;
    inline static int s_lastId{ 0 };
    bool m_isDealer{ false };
    std::string m_name;
    int m_id{};
    int m_stack{};

    poker::Hand m_hand;
    int m_currentBetInRound{ 0 };
    bool m_inHand{ false };
    bool m_folded{ false };
    bool m_allIn{ false };
    bool m_acted{ false };

protected:
    std::unique_ptr<IBettingStrategy> m_strategy;
    std::string Header() const;
};

std::ostream& operator<<(std::ostream& out, const BasePlayer& player);
