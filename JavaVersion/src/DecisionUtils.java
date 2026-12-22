import java.util.List;

public final class DecisionUtils {
    private DecisionUtils() {
    }

    public static String describe(PlayerDecision decision) {
        return switch (decision) {
            case FoldAction fold -> "fold";
            case CheckAction check -> "check";
            case CallAction call -> "call";
            case RaiseAction raise ->
                    "raise " + raise.amount().getAmount() + " chips";
            case AllInAction allIn ->
                    "all-in " + allIn.amount().getAmount() + " chips";
            case InvalidAction invalid ->
                    "invalid: " + invalid.message();
        };
    }

    public static Chips totalAmount(List<PlayerDecision> decisions) {
        return decisions.stream()
                .map(decision -> switch (decision) {
                    case RaiseAction raise -> raise.amount();
                    case AllInAction allIn -> allIn.amount();
                    case FoldAction fold -> new Chips(0);
                    case CheckAction check -> new Chips(0);
                    case CallAction call -> new Chips(0);
                    case InvalidAction invalid -> new Chips(0);
                })
                .reduce(new Chips(0), Chips::plus);
    }
}
