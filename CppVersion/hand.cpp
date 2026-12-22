#include "hand.hpp"

namespace poker {

    void Hand::AddCard(const Card& card)
    {
        m_cards.push_back(card);
    }

    void Hand::Clear()
    {
        m_cards.clear();
    }

    Combination Hand::FindBestCombination(const std::vector<Card>& community) const
    {
        std::vector<Card> all;
        all.reserve(m_cards.size() + community.size());
        all.insert(all.end(), m_cards.begin(), m_cards.end());
        all.insert(all.end(), community.begin(), community.end());
        return Combination::EvaluateBest(all);
    }

} // namespace poker
