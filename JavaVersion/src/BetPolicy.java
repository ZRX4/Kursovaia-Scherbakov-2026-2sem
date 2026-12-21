import java.util.function.BiFunction;

public class BetPolicy {
    private BiFunction<Chips, Integer, Chips> rule;

    public BetPolicy(BiFunction<Chips, Integer, Chips> rule) {
        this.rule = rule;
    }

    public void setRule(BiFunction<Chips, Integer, Chips> rule) {
        this.rule = rule;
    }

    public Chips decide(Chips currentBet, int stack) {
        return rule.apply(currentBet, stack);
    }
}
