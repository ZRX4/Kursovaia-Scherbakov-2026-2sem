#pragma once

#include "combination.hpp"

#include <vector>

namespace poker {

    class Hand {
    public:
        void AddCard(const Card& card);
        void Clear();

        [[nodiscard]] const std::vector<Card>& Cards() const { return m_cards; }
        [[nodiscard]] Combination FindBestCombination(const std::vector<Card>& community) const;

    private:
        std::vector<Card> m_cards;
    };

} // namespace poker
