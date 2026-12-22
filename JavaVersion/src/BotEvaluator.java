import java.util.List;

final class BotEvaluator {
    private BotEvaluator() {
    }

    enum Strength {
        WEAK,
        MEDIUM,
        STRONG
    }

    static boolean hasFlushDraw(BasePlayer player, Table table) {
        List<Card> community = table.getCommunityCards();
        List<Card> hole = player.getHand().cards();

        if (community.size() < 3 || community.size() >= 5) {
            return false;
        }

        int[] suitCount = new int[4];
        for (Card card : hole) {
            Suit suit = card.getSuit();
            if (suit != null && suit != Suit.UNKNOWN) {
                ++suitCount[suit.ordinal()];
            }
        }
        for (Card card : community) {
            Suit suit = card.getSuit();
            if (suit != null && suit != Suit.UNKNOWN) {
                ++suitCount[suit.ordinal()];
            }
        }

        for (int count : suitCount) {
            if (count == 4) {
                return true;
            }
        }
        return false;
    }

    static Strength preflopStrength(BasePlayer player) {
        List<Card> hole = player.getHand().cards();
        if (hole.size() < 2) {
            return Strength.WEAK;
        }

        int first = hole.get(0).getRank().getValue();
        int second = hole.get(1).getRank().getValue();
        int high = Math.max(first, second);
        int low = Math.min(first, second);
        boolean pair = first == second;
        boolean suited = hole.get(0).getSuit() == hole.get(1).getSuit();

        if (pair) {
            return high >= 10 ? Strength.STRONG : Strength.MEDIUM;
        }
        if (high == 14 && low >= 12) return Strength.STRONG; // AK, AQ
        if (high >= 13 && low >= 12) return Strength.STRONG; // KQ
        if (high == 14 && low >= 9) return Strength.MEDIUM;  // A9+
        if (high >= 12 && low >= 10) return Strength.MEDIUM; // QJ, QT, KJ, KT
        if (suited && high >= 10 && low >= 8) return Strength.MEDIUM;
        return Strength.WEAK;
    }

    static Strength postflopStrength(BasePlayer player, Table table) {
        Combination combination = player.getHand()
                .findBestCombination(table.getCommunityCards());
        HandCategory category = combination.getCategory();

        if (category.ordinal() >= HandCategory.TWO_PAIR.ordinal()) {
            return Strength.STRONG;
        }

        if (category == HandCategory.PAIR) {
            if (hasFlushDraw(player, table)) {
                return Strength.STRONG;
            }

            int pairRank = combination.getTiebreak().isEmpty()
                    ? 0 : combination.getTiebreak().get(0);
            int boardHigh = 0;
            for (Card card : table.getCommunityCards()) {
                boardHigh = Math.max(boardHigh, card.getRank().getValue());
            }

            if (pairRank >= 12 && pairRank >= boardHigh) {
                return Strength.STRONG;
            }
            return Strength.MEDIUM;
        }

        if (category == HandCategory.HIGH_CARD && hasFlushDraw(player, table)) {
            return Strength.MEDIUM;
        }

        return Strength.WEAK;
    }

    static Strength handStrength(BasePlayer player, Table table) {
        if (table.getCommunityCards().isEmpty()) {
            return preflopStrength(player);
        }
        return postflopStrength(player, table);
    }

    static int toCall(BasePlayer player, Table table) {
        return Math.max(0, table.getCurrentBet() - player.getCurrentBetInRound());
    }

    static double potOdds(BasePlayer player, Table table) {
        int toCall = toCall(player, table);
        if (toCall <= 0) {
            return 0.0;
        }
        double potAfterCall = (double) table.pot() + toCall;
        return (double) toCall / potAfterCall;
    }

    static boolean canRaise(BasePlayer player, Table table) {
        if (table.getRaiseCount() >= 3) {
            return false;
        }

        int currentBet = table.getCurrentBet();
        int minTarget = currentBet + Math.max(table.getMinRaise(), table.getBigBlind());
        int maxTarget = player.getCurrentBetInRound() + player.getStack();

        return maxTarget >= minTarget && player.getStack() > 0;
    }

    static int raiseTarget(BasePlayer player, Table table) {
        int currentBet = table.getCurrentBet();
        int minRaise = Math.max(table.getMinRaise(), table.getBigBlind());
        int minTarget = currentBet + minRaise;
        int maxTarget = player.getCurrentBetInRound() + player.getStack();

        int potBet = Math.max(table.getBigBlind(), table.pot() / 2);
        int target = currentBet + Math.max(minRaise, potBet);
        target = Math.min(target, maxTarget);
        if (target < minTarget) {
            target = minTarget;
        }
        return target;
    }

    static PlayerDecision makeRaiseOrFallback(BasePlayer player, Table table,
                                               Strength strength) {
        int toCall = toCall(player, table);

        if (strength == Strength.STRONG && canRaise(player, table)) {
            return new RaiseAction(new Chips(raiseTarget(player, table)));
        }

        if (toCall == 0) {
            return new CheckAction();
        }

        if (player.getStack() > 0) {
            return new CallAction();
        }

        return new FoldAction();
    }
}
