#include "table.hpp"

#include "base_player.hpp"

#include <algorithm>
#include <iostream>

namespace poker {

    namespace {

        const char* StageName(BettingStage stage)
        {
            switch (stage)
            {
            case BettingStage::Preflop: return "Префлоп";
            case BettingStage::Flop:    return "Флоп";
            case BettingStage::Turn:    return "Тёрн";
            case BettingStage::River:   return "Ривер";
            case BettingStage::Showdown: return "Вскрытие";
            default: return "?";
            }
        }

    } // namespace

    Table::Table(int smallBlind, int bigBlind)
        : m_smallBlind{ smallBlind > 0 ? smallBlind : 50 }
        , m_bigBlind{ bigBlind > 0 ? bigBlind : 100 }
        , m_minRaise{ m_bigBlind }
    {
    }

    void Table::ClearPlayers()
    {
        m_players.clear();
        m_communityCards.clear();
        m_bank.Reset(0);
        m_dealerIndex = 0;
        m_smallBlindSeat = -1;
        m_bigBlindSeat = -1;
        m_currentBet = 0;
        m_minRaise = m_bigBlind;
        m_raiseCount = 0;
        m_currentActor = -1;
        m_stage = BettingStage::Preflop;
    }

    void Table::AddPlayer(std::unique_ptr<BasePlayer> player)
    {
        if (player && static_cast<int>(m_players.size()) < MAX_PLAYERS)
        {
            m_players.push_back(std::move(player));
        }
    }

    int Table::PlayerCount() const
    {
        return static_cast<int>(m_players.size());
    }

    BasePlayer* Table::GetPlayer(int seat)
    {
        if (seat < 0 || seat >= static_cast<int>(m_players.size()))
        {
            return nullptr;
        }
        return m_players[seat].get();
    }

    const BasePlayer* Table::GetPlayer(int seat) const
    {
        if (seat < 0 || seat >= static_cast<int>(m_players.size()))
        {
            return nullptr;
        }
        return m_players[seat].get();
    }

    const std::vector<std::unique_ptr<BasePlayer>>& Table::Players() const
    {
        return m_players;
    }

    int Table::PlayersWithChips() const
    {
        int count = 0;
        for (const auto& player : m_players)
        {
            if (player->GetStack() > 0) ++count;
        }
        return count;
    }

    int Table::NextSeatWithChips(int from) const
    {
        const int count = static_cast<int>(m_players.size());
        if (count == 0) return -1;

        for (int step = 1; step <= count; ++step)
        {
            const int index = ((from + step) % count + count) % count;
            if (m_players[index]->GetStack() > 0)
            {
                return index;
            }
        }
        return -1;
    }

    int Table::NextActorAfter(int from) const
    {
        const int count = static_cast<int>(m_players.size());
        if (count == 0) return -1;

        for (int step = 1; step <= count; ++step)
        {
            const int index = ((from + step) % count + count) % count;
            const BasePlayer* player = m_players[index].get();
            if (player->IsInHand() && !player->HasFolded() && !player->IsAllIn())
            {
                return index;
            }
        }
        return -1;
    }

    int Table::NextSeatInHand(int from) const
    {
        const int count = static_cast<int>(m_players.size());
        if (count == 0) return -1;

        for (int step = 1; step <= count; ++step)
        {
            const int index = ((from + step) % count + count) % count;
            if (m_players[index]->IsInHand())
            {
                return index;
            }
        }
        return -1;
    }

    int Table::PutChips(int seat, int amount)
    {
        BasePlayer* player = GetPlayer(seat);
        if (!player || amount <= 0) return 0;

        const int actual = std::min(amount, player->GetStack());
        if (actual <= 0) return 0;

        player->RemoveChips(actual);
        player->AddCurrentBet(actual);
        m_bank.AddContribution(seat, actual);

        if (player->GetStack() == 0)
        {
            player->SetAllIn(true);
        }

        return actual;
    }

    void Table::RefundUncalled(int seat, int amount)
    {
        BasePlayer* player = GetPlayer(seat);
        if (!player || amount <= 0) return;
        m_bank.Refund(seat, amount);
        player->AddChips(amount);
    }

    void Table::PostBlinds()
    {
        m_smallBlindSeat = -1;
        m_bigBlindSeat = -1;

        int inHand = 0;
        for (const auto& player : m_players)
        {
            if (player->IsInHand()) ++inHand;
        }
        if (inHand < 2) return;

        const int dealer = GetPlayer(m_dealerIndex) && GetPlayer(m_dealerIndex)->IsInHand()
            ? m_dealerIndex
            : NextSeatInHand(m_dealerIndex);

        if (inHand == 2)
        {
            // Хедз-ап: дилер ставит малый блайнд.
            m_smallBlindSeat = dealer;
            m_bigBlindSeat = NextSeatInHand(m_smallBlindSeat);
        }
        else
        {
            m_smallBlindSeat = NextSeatInHand(dealer);
            m_bigBlindSeat = NextSeatInHand(m_smallBlindSeat);
        }

        if (m_smallBlindSeat >= 0) PutChips(m_smallBlindSeat, m_smallBlind);
        if (m_bigBlindSeat >= 0) PutChips(m_bigBlindSeat, m_bigBlind);
    }

    void Table::DealHoleCards()
    {
        const int count = static_cast<int>(m_players.size());
        for (int round = 0; round < 2; ++round)
        {
            for (int step = 1; step <= count; ++step)
            {
                const int index = (m_dealerIndex + step) % count;
                if (m_players[index]->IsInHand())
                {
                    m_players[index]->AddHoleCard(m_deck.DealOne());
                }
            }
        }
    }

    void Table::DealCommunityCards(int count)
    {
        for (int i = 0; i < count; ++i)
        {
            Card card = m_deck.DealOne();
            card.Open();
            m_communityCards.push_back(card);
        }
    }

    void Table::BeginBettingRound()
    {
        m_currentBet = 0;
        m_minRaise = m_bigBlind;
        m_raiseCount = 0;

        for (auto& player : m_players)
        {
            if (player->IsInHand())
            {
                player->SetCurrentBetInRound(0);
                player->SetActed(false);
            }
        }

        m_currentActor = NextActorAfter(m_dealerIndex);
    }

    void Table::StartHand(int dealerSeat)
    {
        m_dealerIndex = dealerSeat;
        m_stage = BettingStage::Preflop;
        m_currentBet = 0;
        m_minRaise = m_bigBlind;
        m_raiseCount = 0;
        m_currentActor = -1;
        m_communityCards.clear();
        m_bank.Reset(static_cast<int>(m_players.size()));

        for (auto& player : m_players)
        {
            player->ResetForHand();
        }

        m_deck.Shuffle();
        PostBlinds();
        DealHoleCards();

        // Номинальная ставка раунда равна большому блайнду, даже если
        // у игрока на BB не хватило фишек на полный блайнд.
        m_currentBet = m_bigBlind;
        m_minRaise = m_bigBlind;
        m_currentActor = NextActorAfter(m_bigBlindSeat);
    }

    void Table::StartFlop()
    {
        m_stage = BettingStage::Flop;
        DealCommunityCards(3);
        BeginBettingRound();
    }

    void Table::StartTurn()
    {
        m_stage = BettingStage::Turn;
        DealCommunityCards(1);
        BeginBettingRound();
    }

    void Table::StartRiver()
    {
        m_stage = BettingStage::River;
        DealCommunityCards(1);
        BeginBettingRound();
    }

    int Table::AliveCount() const
    {
        int count = 0;
        for (const auto& player : m_players)
        {
            if (player->IsInHand() && !player->HasFolded()) ++count;
        }
        return count;
    }

    bool Table::IsBettingRoundComplete() const
    {
        if (AliveCount() <= 1)
        {
            return true;
        }

        for (const auto& player : m_players)
        {
            if (!player->IsInHand() || player->HasFolded() || player->IsAllIn())
            {
                continue;
            }
            if (!player->HasActed())
            {
                return false;
            }
            if (player->GetCurrentBetInRound() != m_currentBet)
            {
                return false;
            }
        }
        return true;
    }

    void Table::PrintState(bool revealAll) const
    {
        std::cout << "\n=== Стол | " << StageName(m_stage)
                  << " | Банк: " << m_bank.Total()
                  << " | Ставка раунда: " << m_currentBet << " ===\n";

        std::cout << "Общие карты: ";
        if (m_communityCards.empty())
        {
            std::cout << "(нет)";
        }
        else
        {
            for (const Card& card : m_communityCards)
            {
                std::cout << card.ToString() << " ";
            }
        }
        std::cout << "\n";

        for (int i = 0; i < static_cast<int>(m_players.size()); ++i)
        {
            const BasePlayer* player = m_players[i].get();
            std::cout << "  [" << i << "] " << player->GetName()
                      << " стек=" << player->GetStack()
                      << " ставка=" << player->GetCurrentBetInRound();

            if (i == m_dealerIndex) std::cout << " (D)";
            if (i == m_currentActor) std::cout << " <- ход";

            if (!player->IsInHand())
            {
                std::cout << " [выбыл]";
            }
            else if (player->HasFolded())
            {
                std::cout << " [фолд]";
            }
            else if (player->IsAllIn())
            {
                std::cout << " [олл-ин]";
            }

            if (player->IsInHand() && !player->HasFolded())
            {
                std::cout << " карты: ";
                if (revealAll || player->IsHuman())
                {
                    for (const Card& card : player->GetHand().Cards())
                    {
                        std::cout << card.ToString() << " ";
                    }
                }
                else
                {
                    for (std::size_t c = 0; c < player->GetHand().Cards().size(); ++c)
                    {
                        std::cout << "?? ";
                    }
                }
            }
            std::cout << "\n";
        }
    }

} // namespace poker
