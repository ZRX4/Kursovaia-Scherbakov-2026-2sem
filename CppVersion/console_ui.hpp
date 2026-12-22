#pragma once

#include "table.hpp"

#include <string>
#include <vector>

class ConsoleUI {
public:
    void Initialize();

    void Draw(const poker::Table& table,
        const std::vector<std::string>& log,
        bool revealAll = false,
        int timerSeat = -1,
        int timer = -1,
        const std::string& prompt = "");

    void DrawMenu(const std::string& title,
        const std::vector<std::string>& lines,
        const std::string& prompt);
};
