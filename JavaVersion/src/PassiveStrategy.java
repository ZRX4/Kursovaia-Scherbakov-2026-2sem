public class PassiveStrategy implements BettingStrategy {
    @Override
    public PlayerDecision chooseAction(BasePlayer player, Table table) {
        int toCall = BotEvaluator.toCall(player, table);
        BotEvaluator.Strength strength = BotEvaluator.handStrength(player, table);

        if (toCall == 0) {
            return new CheckAction();
        }

        if (strength == BotEvaluator.Strength.STRONG) {
            return new CallAction();
        }

        if (strength == BotEvaluator.Strength.MEDIUM) {
            if (toCall <= player.getStack()
                    && (toCall <= table.getBigBlind() * 2
                        || BotEvaluator.potOdds(player, table) <= 0.40)) {
                return new CallAction();
            }
            if (player.getStack() > 0 && toCall <= player.getStack() / 3) {
                return new CallAction();
            }
            return new FoldAction();
        }

        if (toCall <= player.getStack()
                && toCall <= table.getBigBlind() / 2) {
            return new CallAction();
        }
        return new FoldAction();
    }

    @Override
    public String name() {
        return "Passive";
    }

    @Override
    public int calculateBet(int currentBet, int stack) {
        return currentBet;
    }
}
