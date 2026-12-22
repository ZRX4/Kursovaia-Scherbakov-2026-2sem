public class AggressiveStrategy implements BettingStrategy {
    @Override
    public PlayerDecision chooseAction(BasePlayer player, Table table) {
        int toCall = BotEvaluator.toCall(player, table);
        BotEvaluator.Strength strength = BotEvaluator.handStrength(player, table);

        if (strength == BotEvaluator.Strength.STRONG) {
            return BotEvaluator.makeRaiseOrFallback(player, table, strength);
        }

        if (toCall == 0) {
            return new CheckAction();
        }

        if (strength == BotEvaluator.Strength.MEDIUM) {
            if (toCall <= player.getStack()
                    && (toCall <= table.getBigBlind() * 2
                        || BotEvaluator.potOdds(player, table) <= 0.35)) {
                return new CallAction();
            }
            if (player.getStack() > 0 && toCall <= player.getStack() / 3) {
                return new CallAction();
            }
            return new FoldAction();
        }

        // Слабая рука: дёшево зайти можно, дорого — фолд.
        if (toCall <= player.getStack()
                && toCall <= table.getBigBlind() / 2) {
            return new CallAction();
        }
        return new FoldAction();
    }

    @Override
    public String name() {
        return "Aggressive";
    }

    @Override
    public int calculateBet(int currentBet, int stack) {
        return Math.min(currentBet * 2, stack);
    }
}
