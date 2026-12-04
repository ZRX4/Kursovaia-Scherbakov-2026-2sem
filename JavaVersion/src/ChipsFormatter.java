final class ChipsFormatter {
    private ChipsFormatter() {
    }

    static String format(Chips chips) {
        return chips.rawAmount() + " chips (formatter)";
    }
}