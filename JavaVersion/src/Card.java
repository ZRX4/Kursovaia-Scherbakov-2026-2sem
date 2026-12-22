import java.util.Objects;

public class Card implements Comparable<Card> {
    private final Suit suit;
    private final Rank rank;
    private boolean isOpen;

    public Card(Suit suit, Rank rank) {
        this.suit = suit;
        this.rank = rank;
        this.isOpen = false;
    }

    public Suit getSuit() { return suit; }
    public Rank getRank() { return rank; }
    public boolean isOpen() { return isOpen; }

    public void open() {
        isOpen = true;
    }

    @Override
    public String toString() {
        return rank.getShortName() + suit.getShortName();
    }

    @Override
    public int compareTo(Card other) {
        int rankCompare = Integer.compare(this.rank.getValue(), other.rank.getValue());
        if (rankCompare != 0) {
            return rankCompare;
        }
        return this.suit.compareTo(other.suit);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Card other)) return false;
        return suit == other.suit && rank == other.rank;
    }

    @Override
    public int hashCode() {
        return Objects.hash(suit, rank);
    }
}
