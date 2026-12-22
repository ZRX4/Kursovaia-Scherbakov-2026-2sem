#pragma once

#include <vector>

namespace poker {

    struct SidePot {
        int amount{ 0 };
        std::vector<int> eligible; // индексы мест, которые могут выиграть этот банк
    };

    class Bank {
    public:
        void Reset(int playerCount);
        void AddContribution(int seat, int amount);
        void Refund(int seat, int amount);

        [[nodiscard]] int Total() const { return m_total; }
        [[nodiscard]] int Contribution(int seat) const;

        [[nodiscard]] std::vector<SidePot> BuildSidePots(
            const std::vector<bool>& active) const;

    private:
        std::vector<int> m_contributions;
        int m_total{ 0 };
    };

} // namespace poker
