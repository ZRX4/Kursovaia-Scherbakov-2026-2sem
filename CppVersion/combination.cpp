#include "combination.hpp"

#include <algorithm>
#include <set>
#include <sstream>

namespace poker {

    namespace {

        std::string RankName(int rank)
        {
            if (rank >= 2 && rank <= 10) return std::to_string(rank);
            switch (rank)
            {
            case 11: return "J";
            case 12: return "Q";
            case 13: return "K";
            case 14: return "A";
            default: return "?";
            }
        }

    } // namespace

    Combination::Combination(HandCategory category, std::vector<int> tiebreak)
        : m_category{ category }
        , m_tiebreak{ std::move(tiebreak) }
    {
    }

    int Combination::GetHighCard() const
    {
        return m_tiebreak.empty() ? 0 : m_tiebreak.front();
    }

    Combination Combination::EvaluateFive(const std::array<Card, 5>& cards)
    {
        std::array<int, 15> rankCount{};
        std::array<int, 4> suitCount{};
        std::vector<int> ranks;

        for (const Card& card : cards)
        {
            const int rank = static_cast<int>(card.GetRank());
            const int suit = static_cast<int>(card.GetSuit());
            if (rank >= 2 && rank <= 14)
            {
                ++rankCount[rank];
                ranks.push_back(rank);
            }
            if (suit >= 0 && suit < 4)
            {
                ++suitCount[suit];
            }
        }

        std::sort(ranks.rbegin(), ranks.rend());

        const bool isFlush = std::any_of(suitCount.begin(), suitCount.end(),
            [](int count) { return count >= 5; });

        int uniqueCount = 0;
        for (int rank = 2; rank <= 14; ++rank)
        {
            if (rankCount[rank] > 0) ++uniqueCount;
        }

        int straightHigh = 0;
        if (uniqueCount == 5)
        {
            if (rankCount[14] && rankCount[2] && rankCount[3] &&
                rankCount[4] && rankCount[5])
            {
                straightHigh = 5; // колесо A-2-3-4-5
            }
            else
            {
                for (int high = 14; high >= 5; --high)
                {
                    bool ok = true;
                    for (int rank = high - 4; rank <= high; ++rank)
                    {
                        if (rankCount[rank] == 0)
                        {
                            ok = false;
                            break;
                        }
                    }
                    if (ok)
                    {
                        straightHigh = high;
                        break;
                    }
                }
            }
        }

        std::vector<int> pairs;
        std::vector<int> trips;
        int four = 0;

        for (int rank = 14; rank >= 2; --rank)
        {
            if (rankCount[rank] == 4) four = rank;
            else if (rankCount[rank] == 3) trips.push_back(rank);
            else if (rankCount[rank] == 2) pairs.push_back(rank);
        }

        if (isFlush && straightHigh != 0)
        {
            return Combination{ HandCategory::StraightFlush, { straightHigh } };
        }

        if (four != 0)
        {
            int kicker = 0;
            for (int rank : ranks)
            {
                if (rank != four)
                {
                    kicker = rank;
                    break;
                }
            }
            return Combination{ HandCategory::FourOfAKind, { four, kicker } };
        }

        if (!trips.empty() && (!pairs.empty() || trips.size() >= 2))
        {
            const int trip = trips.front();
            const int pair = !pairs.empty() ? pairs.front() : trips[1];
            return Combination{ HandCategory::FullHouse, { trip, pair } };
        }

        if (isFlush)
        {
            std::vector<int> tiebreak;
            for (int i = 0; i < 5 && i < static_cast<int>(ranks.size()); ++i)
            {
                tiebreak.push_back(ranks[i]);
            }
            return Combination{ HandCategory::Flush, tiebreak };
        }

        if (straightHigh != 0)
        {
            return Combination{ HandCategory::Straight, { straightHigh } };
        }

        if (!trips.empty())
        {
            const int trip = trips.front();
            std::vector<int> kickers;
            for (int rank : ranks)
            {
                if (rank != trip)
                {
                    kickers.push_back(rank);
                    if (kickers.size() == 2) break;
                }
            }
            return Combination{ HandCategory::ThreeOfAKind,
                { trip, kickers.empty() ? 0 : kickers[0],
                  kickers.size() > 1 ? kickers[1] : 0 } };
        }

        if (pairs.size() >= 2)
        {
            const int highPair = std::max(pairs[0], pairs[1]);
            const int lowPair = std::min(pairs[0], pairs[1]);
            int kicker = 0;
            for (int rank : ranks)
            {
                if (rank != highPair && rank != lowPair)
                {
                    kicker = rank;
                    break;
                }
            }
            return Combination{ HandCategory::TwoPair, { highPair, lowPair, kicker } };
        }

        if (pairs.size() == 1)
        {
            const int pair = pairs.front();
            std::vector<int> kickers;
            for (int rank : ranks)
            {
                if (rank != pair)
                {
                    kickers.push_back(rank);
                    if (kickers.size() == 3) break;
                }
            }
            while (kickers.size() < 3) kickers.push_back(0);
            return Combination{ HandCategory::Pair,
                { pair, kickers[0], kickers[1], kickers[2] } };
        }

        std::vector<int> tiebreak;
        for (int i = 0; i < 5 && i < static_cast<int>(ranks.size()); ++i)
        {
            tiebreak.push_back(ranks[i]);
        }
        while (tiebreak.size() < 5) tiebreak.push_back(0);
        return Combination{ HandCategory::HighCard, tiebreak };
    }

    Combination Combination::EvaluateBest(const std::vector<Card>& cards)
    {
        if (cards.size() < 5)
        {
            std::vector<int> ranks;
            for (const Card& card : cards)
            {
                ranks.push_back(static_cast<int>(card.GetRank()));
            }
            std::sort(ranks.rbegin(), ranks.rend());
            while (ranks.size() < 5) ranks.push_back(0);
            return Combination{ HandCategory::HighCard, ranks };
        }

        bool hasBest = false;
        Combination best;
        const int n = static_cast<int>(cards.size());

        for (int a = 0; a < n; ++a)
        {
            for (int b = a + 1; b < n; ++b)
            {
                for (int c = b + 1; c < n; ++c)
                {
                    for (int d = c + 1; d < n; ++d)
                    {
                        for (int e = d + 1; e < n; ++e)
                        {
                            std::array<Card, 5> subset{
                                cards[a], cards[b], cards[c], cards[d], cards[e]
                            };
                            Combination current = EvaluateFive(subset);
                            if (!hasBest || current.Compare(best) > 0)
                            {
                                best = current;
                                hasBest = true;
                            }
                        }
                    }
                }
            }
        }

        return best;
    }

    int Combination::Compare(const Combination& other) const
    {
        const int categoryCompare =
            static_cast<int>(m_category) - static_cast<int>(other.m_category);
        if (categoryCompare != 0)
        {
            return categoryCompare < 0 ? -1 : 1;
        }

        const std::size_t count = std::max(m_tiebreak.size(), other.m_tiebreak.size());
        for (std::size_t i = 0; i < count; ++i)
        {
            const int left = i < m_tiebreak.size() ? m_tiebreak[i] : 0;
            const int right = i < other.m_tiebreak.size() ? other.m_tiebreak[i] : 0;
            if (left != right) return left < right ? -1 : 1;
        }
        return 0;
    }

    bool Combination::operator==(const Combination& other) const
    {
        return Compare(other) == 0;
    }

    std::string Combination::Describe() const
    {
        const int high = GetHighCard();
        switch (m_category)
        {
        case HandCategory::StraightFlush:
            if (high == 14) return "Роял-флеш";
            return "Стрит-флеш (" + RankName(high) + ")";
        case HandCategory::FourOfAKind:
            return "Каре (" + RankName(high) + ")";
        case HandCategory::FullHouse:
            return "Фулл-хаус (" + RankName(high) + " над " +
                RankName(m_tiebreak.size() > 1 ? m_tiebreak[1] : 0) + ")";
        case HandCategory::Flush:
            return "Флеш (" + RankName(high) + ")";
        case HandCategory::Straight:
            return "Стрит (" + RankName(high) + ")";
        case HandCategory::ThreeOfAKind:
            return "Сет (" + RankName(high) + ")";
        case HandCategory::TwoPair:
            return "Две пары (" + RankName(high) + ", " +
                RankName(m_tiebreak.size() > 1 ? m_tiebreak[1] : 0) + ")";
        case HandCategory::Pair:
            return "Пара (" + RankName(high) + ")";
        case HandCategory::HighCard:
        default:
            return "Старшая карта (" + RankName(high) + ")";
        }
    }

} // namespace poker
