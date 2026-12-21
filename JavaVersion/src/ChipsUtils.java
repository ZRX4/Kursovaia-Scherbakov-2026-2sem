import java.util.List;

public final class ChipsUtils {
    public static final Chips[] BLINDS = {
        new Chips(50),
        new Chips(100)
    };

    private ChipsUtils() {
    }

    public static Chips sum(List<Chips> amounts) {
        return amounts.stream()
                .reduce(new Chips(0), Chips::plus);
    }
}
