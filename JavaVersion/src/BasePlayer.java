import java.util.Objects;

public abstract class BasePlayer implements PlayerAction {
    private static int s_lastId = 0;

    private final int id;
    private final String name;
    private int stack;
    private BettingStrategy strategy;

    private final Hand hand = new Hand();
    private int currentBetInRound;
    private boolean inHand;
    private boolean folded;
    private boolean allIn;
    private boolean acted;

    protected BasePlayer(String name, int stack) {
        this.id = ++s_lastId;
        this.name = name;
        this.stack = stack;
    }

    public String getName() { return name; }
    public int getStack() { return stack; }
    public final int getId() { return id; }

    public void setStrategy(BettingStrategy strategy) {
        this.strategy = strategy;
    }

    protected BettingStrategy getStrategy() {
        return strategy;
    }

    public abstract String decideAction();
    public abstract String describe();
    public abstract BasePlayer clone();
    public abstract PlayerDecision chooseAction(Table table);
    public boolean isHuman() { return false; }

    // --- состояние игрока в текущей раздаче ---

    public void resetForHand() {
        hand.clear();
        currentBetInRound = 0;
        folded = false;
        allIn = false;
        acted = false;
        inHand = stack > 0;
    }

    public void addHoleCard(Card card) {
        hand.addCard(card);
    }

    public Hand getHand() {
        return hand;
    }

    public void setStack(int stack) {
        this.stack = stack;
    }

    public void addChips(int amount) {
        if (amount > 0) {
            stack += amount;
        }
    }

    public void removeChips(int amount) {
        if (amount > 0) {
            stack = Math.max(0, stack - amount);
        }
    }

    public boolean isInHand() { return inHand; }
    public void setInHand(boolean value) { inHand = value; }

    public boolean hasFolded() { return folded; }
    public void setFolded(boolean value) { folded = value; }

    public boolean isAllIn() { return allIn; }
    public void setAllIn(boolean value) { allIn = value; }

    public boolean hasActed() { return acted; }
    public void setActed(boolean value) { acted = value; }

    public int getCurrentBetInRound() { return currentBetInRound; }

    public void setCurrentBetInRound(int value) {
        currentBetInRound = Math.max(0, value);
    }

    public void addCurrentBet(int amount) {
        if (amount > 0) {
            currentBetInRound += amount;
        }
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        BasePlayer that = (BasePlayer) o;
        return id == that.id;
    }

    @Override
    public int hashCode() {
        return Objects.hash(id);
    }

    @Override
    public void makeBet(int amount) {
        if (amount > stack) {
            throw new InsufficientFundsException(amount, stack);
        }
        stack -= amount;
    }

    @Override
    public void fold() {
        folded = true;
    }

    @Override
    public String toString() {
        return describe();
    }
}
