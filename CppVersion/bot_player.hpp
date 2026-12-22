#pragma once

#include "base_player.hpp"
#include "i_player_action.hpp"

#include <string>

class BotPlayer final : public BasePlayer, public IPlayerAction
{
private:
    std::string m_strategyName;

public:
    BotPlayer(std::string_view name, int stack, std::string_view strategy);
    BotPlayer(const BotPlayer& other);
    BotPlayer& operator=(const BotPlayer& other);

    ~BotPlayer() noexcept override;

    std::string Describe() const override;
    std::string DecideAction() const override;
    std::unique_ptr<BasePlayer> Clone() const override;

    poker::Action ChooseAction(const poker::Table& table) const override;

    void MakeBet(int amount) override;
    void Fold() override;
};
