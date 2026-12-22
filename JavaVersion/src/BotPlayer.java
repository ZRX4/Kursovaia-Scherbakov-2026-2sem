public class BotPlayer extends BasePlayer {
    private final String strategyName;

    public BotPlayer(String name, int stack, String strategyName) {
        super(name, stack);
        this.strategyName = strategyName;
    }

    @Override
    public String describe() {
        return getName() + " [" + getStack() + "] [Strategy:" + strategyName + "] (Bot)";
    }

    @Override
    public String decideAction() {
        return getStrategy() != null ? "bet" : "fold";
    }

    @Override
    public BasePlayer clone() {
        return new BotPlayer(getName(), getStack(), strategyName);
    }

    @Override
    public PlayerDecision chooseAction(Table table) {
        if (getStrategy() != null) {
            return getStrategy().chooseAction(this, table);
        }
        return new FoldAction();
    }
}
