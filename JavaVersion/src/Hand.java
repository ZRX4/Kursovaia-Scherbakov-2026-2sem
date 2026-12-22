import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Hand {
    private final List<Card> cards = new ArrayList<>();

    public void addCard(Card card) {
        if (card != null) {
            cards.add(card);
        }
    }

    public void clear() {
        cards.clear();
    }

    public List<Card> cards() {
        return Collections.unmodifiableList(cards);
    }

    public Combination findBestCombination(List<Card> community) {
        List<Card> all = new ArrayList<>(cards.size() + community.size());
        all.addAll(cards);
        all.addAll(community);
        return Combination.evaluateBest(all);
    }
}
