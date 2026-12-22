public enum Suit {
    HEARTS, DIAMONDS, CLUBS, SPADES, UNKNOWN;

    public String getShortName() {
        switch (this) {
            case HEARTS:   return "H";
            case DIAMONDS: return "D";
            case CLUBS:    return "C";
            case SPADES:   return "S";
            default:       return "?";
        }
    }

    public String getSymbol() {
        switch (this) {
            case HEARTS:   return "♥";
            case DIAMONDS: return "♦";
            case CLUBS:    return "♣";
            case SPADES:   return "♠";
            default:       return "?";
        }
    }
}
