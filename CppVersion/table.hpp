#pragma once

#include "bank.hpp"
#include "base_player.hpp"
#include "card.hpp"
#include "deck.hpp"

#include <memory>
#include <vector>

namespace poker {

    enum class BettingStage {
        Preflop,
        Flop,
        Turn,
        River,
        Showdown
    };

    class Table {
    public:
        static constexpr int MAX_PLAYERS = 5;

        explicit Table(int smallBlind = 50, int bigBlind = 100);

        void ClearPlayers();
        void AddPlayer(std::unique_ptr<BasePlayer> player);
        [[nodiscard]] int PlayerCount() const;
        [[nodiscard]] BasePlayer* GetPlayer(int seat);
        [[nodiscard]] const BasePlayer* GetPlayer(int seat) const;
        [[nodiscard]] const std::vector<std::unique_ptr<BasePlayer>>& Players() const;
        [[nodiscard]] int PlayersWithChips() const;

        [[nodiscard]] int NextSeatWithChips(int from) const;
        [[nodiscard]] int NextActorAfter(int from) const;

        void StartHand(int dealerSeat);
        void StartFlop();
        void StartTurn();
        void StartRiver();

        [[nodiscard]] int AliveCount() const;
        [[nodiscard]] bool IsBettingRoundComplete() const;
        [[nodiscard]] int GetCurrentActor() const { return m_currentActor; }
        void SetCurrentActor(int seat) { m_currentActor = seat; }

        [[nodiscard]] int GetDealerIndex() const { return m_dealerIndex; }
        [[nodiscard]] int GetCurrentBet() const { return m_currentBet; }
        [[nodiscard]] int GetMinRaise() const { return m_minRaise; }
        [[nodiscard]] int GetBigBlind() const { return m_bigBlind; }
        [[nodiscard]] int GetSmallBlind() const { return m_smallBlind; }
        [[nodiscard]] int GetRaiseCount() const { return m_raiseCount; }
        [[nodiscard]] BettingStage GetStage() const { return m_stage; }
        void IncrementRaiseCount() { ++m_raiseCount; }
        void SetCurrentBet(int value) { m_currentBet = value; }
        void SetMinRaise(int value) { m_minRaise = value; }

        [[nodiscard]] int Pot() const { return m_bank.Total(); }
        [[nodiscard]] int Contribution(int seat) const { return m_bank.Contribution(seat); }
        [[nodiscard]] const std::vector<Card>& GetCommunityCards() const { return m_communityCards; }
        [[nodiscard]] const Bank& GetBank() const { return m_bank; }

        int PutChips(int seat, int amount);
        void RefundUncalled(int seat, int amount);

        void PrintState(bool revealAll = false) const;

    private:
        std::vector<std::unique_ptr<BasePlayer>> m_players;
        Deck m_deck;
        Bank m_bank;
        std::vector<Card> m_communityCards;

        int m_smallBlind{ 50 };
        int m_bigBlind{ 100 };
        int m_dealerIndex{ 0 };
        int m_smallBlindSeat{ -1 };
        int m_bigBlindSeat{ -1 };
        int m_currentBet{ 0 };
        int m_minRaise{ 100 };
        int m_raiseCount{ 0 };
        int m_currentActor{ -1 };
        BettingStage m_stage{ BettingStage::Preflop };

        void PostBlinds();
        void DealHoleCards();
        void DealCommunityCards(int count);
        void BeginBettingRound();
        [[nodiscard]] int NextSeatInHand(int from) const;
    };

} // namespace poker
