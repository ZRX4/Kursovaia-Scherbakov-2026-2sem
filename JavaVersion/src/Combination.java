import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Objects;

public class Combination {
    private final HandCategory category;
    private final List<Integer> tiebreak;

    public Combination(HandCategory category, List<Integer> tiebreak) {
        this.category = Objects.requireNonNull(category);
        this.tiebreak = List.copyOf(tiebreak);
    }

    public HandCategory getCategory() { return category; }
    public List<Integer> getTiebreak() { return tiebreak; }

    public int getHighCard() {
        return tiebreak.isEmpty() ? 0 : tiebreak.get(0);
    }

    public static Combination evaluateFive(List<Card> cards) {
        int[] rankCount = new int[15];
        int[] suitCount = new int[4];
        List<Integer> ranks = new ArrayList<>();

        for (Card card : cards) {
            int rank = card.getRank().getValue();
            Suit suit = card.getSuit();
            if (rank >= 2 && rank <= 14) {
                ++rankCount[rank];
                ranks.add(rank);
            }
            if (suit != null && suit != Suit.UNKNOWN) {
                ++suitCount[suit.ordinal()];
            }
        }

        ranks.sort(Collections.reverseOrder());

        boolean isFlush = Arrays.stream(suitCount).anyMatch(count -> count >= 5);

        int uniqueCount = 0;
        for (int rank = 2; rank <= 14; ++rank) {
            if (rankCount[rank] > 0) ++uniqueCount;
        }

        int straightHigh = 0;
        if (uniqueCount == 5) {
            if (rankCount[14] > 0 && rankCount[2] > 0 && rankCount[3] > 0
                    && rankCount[4] > 0 && rankCount[5] > 0) {
                straightHigh = 5; // колесо A-2-3-4-5
            } else {
                for (int high = 14; high >= 5; --high) {
                    boolean ok = true;
                    for (int rank = high - 4; rank <= high; ++rank) {
                        if (rankCount[rank] == 0) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        straightHigh = high;
                        break;
                    }
                }
            }
        }

        List<Integer> pairs = new ArrayList<>();
        List<Integer> trips = new ArrayList<>();
        int four = 0;

        for (int rank = 14; rank >= 2; --rank) {
            if (rankCount[rank] == 4) {
                four = rank;
            } else if (rankCount[rank] == 3) {
                trips.add(rank);
            } else if (rankCount[rank] == 2) {
                pairs.add(rank);
            }
        }

        if (isFlush && straightHigh != 0) {
            return new Combination(HandCategory.STRAIGHT_FLUSH, List.of(straightHigh));
        }

        if (four != 0) {
            int kicker = 0;
            for (int rank : ranks) {
                if (rank != four) {
                    kicker = rank;
                    break;
                }
            }
            return new Combination(HandCategory.FOUR_OF_A_KIND, List.of(four, kicker));
        }

        if (!trips.isEmpty() && (!pairs.isEmpty() || trips.size() >= 2)) {
            int trip = trips.get(0);
            int pair = !pairs.isEmpty() ? pairs.get(0) : trips.get(1);
            return new Combination(HandCategory.FULL_HOUSE, List.of(trip, pair));
        }

        if (isFlush) {
            List<Integer> best = new ArrayList<>();
            for (int i = 0; i < 5 && i < ranks.size(); ++i) {
                best.add(ranks.get(i));
            }
            return new Combination(HandCategory.FLUSH, best);
        }

        if (straightHigh != 0) {
            return new Combination(HandCategory.STRAIGHT, List.of(straightHigh));
        }

        if (!trips.isEmpty()) {
            int trip = trips.get(0);
            List<Integer> kickers = new ArrayList<>();
            for (int rank : ranks) {
                if (rank != trip) {
                    kickers.add(rank);
                    if (kickers.size() == 2) break;
                }
            }
            while (kickers.size() < 2) kickers.add(0);
            return new Combination(HandCategory.THREE_OF_A_KIND,
                    List.of(trip, kickers.get(0), kickers.get(1)));
        }

        if (pairs.size() >= 2) {
            int highPair = Math.max(pairs.get(0), pairs.get(1));
            int lowPair = Math.min(pairs.get(0), pairs.get(1));
            int kicker = 0;
            for (int rank : ranks) {
                if (rank != highPair && rank != lowPair) {
                    kicker = rank;
                    break;
                }
            }
            return new Combination(HandCategory.TWO_PAIR,
                    List.of(highPair, lowPair, kicker));
        }

        if (pairs.size() == 1) {
            int pair = pairs.get(0);
            List<Integer> kickers = new ArrayList<>();
            for (int rank : ranks) {
                if (rank != pair) {
                    kickers.add(rank);
                    if (kickers.size() == 3) break;
                }
            }
            while (kickers.size() < 3) kickers.add(0);
            return new Combination(HandCategory.PAIR,
                    List.of(pair, kickers.get(0), kickers.get(1), kickers.get(2)));
        }

        List<Integer> highCards = new ArrayList<>();
        for (int i = 0; i < 5 && i < ranks.size(); ++i) {
            highCards.add(ranks.get(i));
        }
        while (highCards.size() < 5) highCards.add(0);
        return new Combination(HandCategory.HIGH_CARD, highCards);
    }

    public static Combination evaluateBest(List<Card> cards) {
        if (cards.size() < 5) {
            List<Integer> ranks = new ArrayList<>();
            for (Card card : cards) {
                ranks.add(card.getRank().getValue());
            }
            ranks.sort(Collections.reverseOrder());
            while (ranks.size() < 5) ranks.add(0);
            return new Combination(HandCategory.HIGH_CARD, ranks);
        }

        Combination best = null;
        int n = cards.size();

        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) {
                for (int c = b + 1; c < n; ++c) {
                    for (int d = c + 1; d < n; ++d) {
                        for (int e = d + 1; e < n; ++e) {
                            List<Card> subset = List.of(
                                    cards.get(a), cards.get(b), cards.get(c),
                                    cards.get(d), cards.get(e));
                            Combination current = evaluateFive(subset);
                            if (best == null || current.compare(best) > 0) {
                                best = current;
                            }
                        }
                    }
                }
            }
        }
        return best;
    }

    public int compare(Combination other) {
        int categoryCompare = Integer.compare(this.category.ordinal(), other.category.ordinal());
        if (categoryCompare != 0) {
            return categoryCompare;
        }

        int count = Math.max(tiebreak.size(), other.tiebreak.size());
        for (int i = 0; i < count; ++i) {
            int left = i < tiebreak.size() ? tiebreak.get(i) : 0;
            int right = i < other.tiebreak.size() ? other.tiebreak.get(i) : 0;
            if (left != right) {
                return Integer.compare(left, right);
            }
        }
        return 0;
    }

    private static String rankName(int rank) {
        if (rank >= 2 && rank <= 10) return String.valueOf(rank);
        switch (rank) {
            case 11: return "J";
            case 12: return "Q";
            case 13: return "K";
            case 14: return "A";
            default: return "?";
        }
    }

    public String describe() {
        int high = getHighCard();
        return switch (category) {
            case STRAIGHT_FLUSH -> high == 14
                    ? "Роял-флеш"
                    : "Стрит-флеш (" + rankName(high) + ")";
            case FOUR_OF_A_KIND -> "Каре (" + rankName(high) + ")";
            case FULL_HOUSE -> "Фулл-хаус (" + rankName(high) + " над "
                    + rankName(tiebreak.size() > 1 ? tiebreak.get(1) : 0) + ")";
            case FLUSH -> "Флеш (" + rankName(high) + ")";
            case STRAIGHT -> "Стрит (" + rankName(high) + ")";
            case THREE_OF_A_KIND -> "Сет (" + rankName(high) + ")";
            case TWO_PAIR -> "Две пары (" + rankName(high) + ", "
                    + rankName(tiebreak.size() > 1 ? tiebreak.get(1) : 0) + ")";
            case PAIR -> "Пара (" + rankName(high) + ")";
            case HIGH_CARD -> "Старшая карта (" + rankName(high) + ")";
        };
    }

    @Override
    public String toString() {
        return describe();
    }
}
