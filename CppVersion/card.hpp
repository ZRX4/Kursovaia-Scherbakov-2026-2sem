#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace poker {

    class Card {
    public:
        enum class Suit : std::uint8_t {
            eHearts = 0, eDiamonds, eClubs, eSpades, eUnknown
        };

        enum class Rank : std::uint8_t {
            eTwo = 2, eThree, eFour, eFive, eSix, eSeven, eEight,
            eNine, eTen, eJack, eQueen, eKing, eAce, eUnknown
        };

    private:
        Suit m_suit{ Suit::eUnknown };
        Rank m_rank{ Rank::eUnknown };
        bool m_isOpen{ false };

    public:
        Card() = default;
        Card(Suit suit, Rank rank);
        ~Card();

        [[nodiscard]] Suit GetSuit() const { return m_suit; }
        [[nodiscard]] Rank GetRank() const { return m_rank; }
        [[nodiscard]] bool IsOpen() const { return m_isOpen; }

        void Open();
        [[nodiscard]] std::string ToString() const;

        [[nodiscard]] bool operator==(const Card& other) const
        {
            return m_suit == other.m_suit && m_rank == other.m_rank;
        }
    };

} // namespace poker
