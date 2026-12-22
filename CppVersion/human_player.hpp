#pragma once

#include "base_player.hpp"
#include "i_player_action.hpp"

class HumanPlayer : public BasePlayer, public IPlayerAction
{
public:
    HumanPlayer(std::string_view name, int stack);
    HumanPlayer(const HumanPlayer& other);
    HumanPlayer& operator=(const HumanPlayer& other);

    ~HumanPlayer() noexcept override;

    std::string Describe() const override;
    std::string DecideAction() const override;
    std::unique_ptr<BasePlayer> Clone() const override;

    poker::Action ChooseAction(const poker::Table& table) const override;
    bool IsHuman() const override { return true; }

    void MakeBet(int amount) override;
    void Fold() override;
};
