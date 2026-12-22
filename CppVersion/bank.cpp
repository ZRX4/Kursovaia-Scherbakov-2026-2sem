#include "bank.hpp"

#include <algorithm>

namespace poker {

    void Bank::Reset(int playerCount)
    {
        m_contributions.assign(static_cast<std::size_t>(playerCount), 0);
        m_total = 0;
    }

    void Bank::AddContribution(int seat, int amount)
    {
        if (seat < 0 || seat >= static_cast<int>(m_contributions.size()) || amount <= 0)
        {
            return;
        }
        m_contributions[seat] += amount;
        m_total += amount;
    }

    void Bank::Refund(int seat, int amount)
    {
        if (seat < 0 || seat >= static_cast<int>(m_contributions.size()) || amount <= 0)
        {
            return;
        }
        const int actual = std::min(amount, m_contributions[seat]);
        m_contributions[seat] -= actual;
        m_total -= actual;
    }

    int Bank::Contribution(int seat) const
    {
        if (seat < 0 || seat >= static_cast<int>(m_contributions.size()))
        {
            return 0;
        }
        return m_contributions[seat];
    }

    std::vector<SidePot> Bank::BuildSidePots(const std::vector<bool>& active) const
    {
        std::vector<int> levels;
        for (int contribution : m_contributions)
        {
            if (contribution > 0) levels.push_back(contribution);
        }
        std::sort(levels.begin(), levels.end());
        levels.erase(std::unique(levels.begin(), levels.end()), levels.end());

        std::vector<SidePot> pots;
        int previous = 0;

        for (int level : levels)
        {
            const int layer = level - previous;
            int contributors = 0;
            std::vector<int> eligible;

            for (std::size_t seat = 0; seat < m_contributions.size(); ++seat)
            {
                if (m_contributions[seat] >= level)
                {
                    ++contributors;
                    if (seat < active.size() && active[seat])
                    {
                        eligible.push_back(static_cast<int>(seat));
                    }
                }
            }

            const int amount = layer * contributors;
            if (amount > 0 && !eligible.empty())
            {
                pots.push_back(SidePot{ amount, std::move(eligible) });
            }
            previous = level;
        }

        return pots;
    }

} // namespace poker
