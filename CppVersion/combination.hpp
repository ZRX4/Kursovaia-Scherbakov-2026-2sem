#pragma once

#include "card.hpp"

#include <array>
#include <string>
#include <vector>

namespace poker {

    enum class HandCategory {
        HighCard = 0,
        Pair,
        TwoPair,
        ThreeOfAKind,
        Straight,
        Flush,
        FullHouse,
        FourOfAKind,
        StraightFlush
    };

    class Combination {
    public:
        Combination() = default;
        Combination(HandCategory category, std::vector<int> tiebreak);

        static Combination EvaluateFive(const std::array<Card, 5>& cards);
        static Combination EvaluateBest(const std::vector<Card>& cards);

        [[nodiscard]] HandCategory GetCategory() const { return m_category; }
        [[nodiscard]] const std::vector<int>& GetTiebreak() const { return m_tiebreak; }
        [[nodiscard]] int GetHighCard() const;

        [[nodiscard]] int Compare(const Combination& other) const;
        [[nodiscard]] bool operator==(const Combination& other) const;
        [[nodiscard]] std::string Describe() const;

    private:
        HandCategory m_category{ HandCategory::HighCard };
        std::vector<int> m_tiebreak;
    };

} // namespace poker
