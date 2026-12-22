#pragma once

#include "combination.hpp"
#include "console_ui.hpp"
#include "table.hpp"

#include <string>
#include <vector>

namespace poker {

    class Game {
    public:
        Game();

        void Run();

    private:
        Table m_table;
        ConsoleUI m_ui;
        std::vector<std::string> m_log;
        std::string m_menuMessage;

        int m_handNumber{ 0 };
        int m_dealerIndex{ -1 };

        void RunSession(int startingStack);
        void SetupPlayers(int startingStack);
        int AskStartingStack();
        void PlayHand();
        void PlayBettingRound();
        bool ValidateAction(int seat, const Action& action, std::string& error) const;
        void ApplyAction(int seat, const Action& action);
        void ResetOthersActed(int actorSeat);
        void FinalizeHand();
        bool ContinueSession();
        void WaitForMainMenu();

        void Log(const std::string& message);
        void Draw(bool revealAll = false, int timerSeat = -1, int timer = -1,
            const std::string& prompt = "");
    };

} // namespace poker
