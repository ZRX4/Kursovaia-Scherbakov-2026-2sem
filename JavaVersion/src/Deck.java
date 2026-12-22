import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

public class Deck {
    public static final int STANDARD_DECK_SIZE = 52;
    public static final int DEMO_DECK_SIZE = 52;

    private static final Rank[] ALL_RANKS = {
        Rank.TWO, Rank.THREE, Rank.FOUR, Rank.FIVE, Rank.SIX, Rank.SEVEN,
        Rank.EIGHT, Rank.NINE, Rank.TEN, Rank.JACK, Rank.QUEEN, Rank.KING, Rank.ACE
    };

    private static final Suit[] ALL_SUITS = {
        Suit.HEARTS, Suit.DIAMONDS, Suit.CLUBS, Suit.SPADES
    };

    private final List<Card> cards = new ArrayList<>();
    private final Random random = new Random();
    private int nextToDeal;

    public Deck(int size) {
        if (!isValidSize(size)) {
            size = STANDARD_DECK_SIZE;
        }

        for (Suit suit : ALL_SUITS) {
            for (Rank rank : ALL_RANKS) {
                if (cards.size() >= size) {
                    break;
                }
                cards.add(new Card(suit, rank));
            }
            if (cards.size() >= size) {
                break;
            }
        }
        this.nextToDeal = 0;
    }

    public Deck() {
        this(STANDARD_DECK_SIZE);
    }

    private static boolean isValidSize(int size) {
        return size > 0 && size <= STANDARD_DECK_SIZE;
    }

    public void shuffle() {
        Collections.shuffle(cards, random);
        nextToDeal = 0;
    }

    public Card dealOne() {
        if (nextToDeal >= cards.size()) {
            return new Card(Suit.UNKNOWN, Rank.UNKNOWN);
        }
        Card original = cards.get(nextToDeal++);
        return new Card(original.getSuit(), original.getRank());
    }

    public void reset() {
        nextToDeal = 0;
        shuffle();
    }

    public int getCardCount() { return cards.size(); }
    public int getRemaining() { return cards.size() - nextToDeal; }

    public void printAll() {
        for (Card card : cards) {
            System.out.print(card + " ");
        }
        System.out.println();
    }
}
