import java.util.Locale;
import java.util.Scanner;

public class HumanPlayer extends BasePlayer {
    private final Scanner input;

    public HumanPlayer(String name, int stack) {
        this(name, stack, new Scanner(System.in));
    }

    public HumanPlayer(String name, int stack, Scanner input) {
        super(name, stack);
        this.input = input;
    }

    @Override
    public boolean isHuman() {
        return true;
    }

    @Override
    public String describe() {
        return getName() + " [" + getStack() + "] (Human)";
    }

    @Override
    public String decideAction() {
        if (getStrategy() != null) {
            int bet = getStrategy().calculateBet(50, getStack());
            return "bet " + bet;
        }
        return "call";
    }

    @Override
    public BasePlayer clone() {
        return new HumanPlayer(getName(), getStack());
    }

    @Override
    public PlayerDecision chooseAction(Table table) {
        if (!input.hasNext()) {
            return new InvalidAction("нет ввода");
        }

        String command = input.next().toLowerCase(Locale.ROOT);

        switch (command) {
            case "fold":
                return new FoldAction();
            case "check":
                return new CheckAction();
            case "call":
                return new CallAction();
            case "allin":
            case "all-in":
                return new AllInAction(new Chips(getStack()));
            case "raise": {
                if (!input.hasNextInt()) {
                    if (input.hasNextLine()) {
                        input.nextLine();
                    }
                    return new InvalidAction("сумма рейза не введена");
                }
                int amount = input.nextInt();
                return new RaiseAction(new Chips(amount));
            }
            default:
                return new InvalidAction("неизвестная команда");
        }
    }
}
