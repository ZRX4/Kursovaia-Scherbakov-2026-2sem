import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Table {
    public static final int MAX_PLAYERS = 5;

    private final List<BasePlayer> players = new ArrayList<>();
    private final Deck deck = new Deck(Deck.STANDARD_DECK_SIZE);
    private final Bank bank = new Bank();
    private final List<Card> communityCards = new ArrayList<>();

    private final int smallBlind;
    private final int bigBlind;
    private int dealerIndex = 0;
    private int smallBlindSeat = -1;
    private int bigBlindSeat = -1;
    private int currentBet = 0;
    private int minRaise = 100;
    private int raiseCount = 0;
    private int currentActor = -1;
    private BettingStage stage = BettingStage.PREFLOP;

    public Table() {
        this(50, 100);
    }

    public Table(int smallBlind, int bigBlind) {
        this.smallBlind = smallBlind > 0 ? smallBlind : 50;
        this.bigBlind = bigBlind > 0 ? bigBlind : 100;
        this.minRaise = this.bigBlind;
    }

    public void clearPlayers() {
        players.clear();
        communityCards.clear();
        bank.reset(0);
        dealerIndex = 0;
        smallBlindSeat = -1;
        bigBlindSeat = -1;
        currentBet = 0;
        minRaise = bigBlind;
        raiseCount = 0;
        currentActor = -1;
        stage = BettingStage.PREFLOP;
    }

    public void addPlayer(BasePlayer player) {
        if (player != null && players.size() < MAX_PLAYERS) {
            players.add(player);
        }
    }

    public int playerCount() {
        return players.size();
    }

    public BasePlayer getPlayer(int seat) {
        if (seat < 0 || seat >= players.size()) {
            return null;
        }
        return players.get(seat);
    }

    public List<BasePlayer> players() {
        return Collections.unmodifiableList(players);
    }

    public int playersWithChips() {
        return (int) players.stream().filter(player -> player.getStack() > 0).count();
    }

    public int nextSeatWithChips(int from) {
        int count = players.size();
        if (count == 0) {
            return -1;
        }
        for (int step = 1; step <= count; ++step) {
            int index = ((from + step) % count + count) % count;
            if (players.get(index).getStack() > 0) {
                return index;
            }
        }
        return -1;
    }

    public int nextActorAfter(int from) {
        int count = players.size();
        if (count == 0) {
            return -1;
        }
        for (int step = 1; step <= count; ++step) {
            int index = ((from + step) % count + count) % count;
            BasePlayer player = players.get(index);
            if (player.isInHand() && !player.hasFolded() && !player.isAllIn()) {
                return index;
            }
        }
        return -1;
    }

    private int nextSeatInHand(int from) {
        int count = players.size();
        if (count == 0) {
            return -1;
        }
        for (int step = 1; step <= count; ++step) {
            int index = ((from + step) % count + count) % count;
            if (players.get(index).isInHand()) {
                return index;
            }
        }
        return -1;
    }

    public int putChips(int seat, int amount) {
        BasePlayer player = getPlayer(seat);
        if (player == null || amount <= 0) {
            return 0;
        }

        int actual = Math.min(amount, player.getStack());
        if (actual <= 0) {
            return 0;
        }

        player.removeChips(actual);
        player.addCurrentBet(actual);
        bank.addContribution(seat, actual);

        if (player.getStack() == 0) {
            player.setAllIn(true);
        }
        return actual;
    }

    public void refundUncalled(int seat, int amount) {
        BasePlayer player = getPlayer(seat);
        if (player == null || amount <= 0) {
            return;
        }
        bank.refund(seat, amount);
        player.addChips(amount);
    }

    private void postBlinds() {
        smallBlindSeat = -1;
        bigBlindSeat = -1;

        int inHand = (int) players.stream().filter(BasePlayer::isInHand).count();
        if (inHand < 2) {
            return;
        }

        BasePlayer dealerPlayer = getPlayer(dealerIndex);
        int dealer = dealerPlayer != null && dealerPlayer.isInHand()
                ? dealerIndex
                : nextSeatInHand(dealerIndex);

        if (inHand == 2) {
            // Хедз-ап: дилер ставит малый блайнд.
            smallBlindSeat = dealer;
            bigBlindSeat = nextSeatInHand(smallBlindSeat);
        } else {
            smallBlindSeat = nextSeatInHand(dealer);
            bigBlindSeat = nextSeatInHand(smallBlindSeat);
        }

        if (smallBlindSeat >= 0) {
            putChips(smallBlindSeat, smallBlind);
        }
        if (bigBlindSeat >= 0) {
            putChips(bigBlindSeat, bigBlind);
        }
    }

    private void dealHoleCards() {
        int count = players.size();
        for (int round = 0; round < 2; ++round) {
            for (int step = 1; step <= count; ++step) {
                int index = (dealerIndex + step) % count;
                if (players.get(index).isInHand()) {
                    players.get(index).addHoleCard(deck.dealOne());
                }
            }
        }
    }

    private void dealCommunityCards(int count) {
        for (int i = 0; i < count; ++i) {
            Card card = deck.dealOne();
            card.open();
            communityCards.add(card);
        }
    }

    private void beginBettingRound() {
        currentBet = 0;
        minRaise = bigBlind;
        raiseCount = 0;

        for (BasePlayer player : players) {
            if (player.isInHand()) {
                player.setCurrentBetInRound(0);
                player.setActed(false);
            }
        }

        currentActor = nextActorAfter(dealerIndex);
    }

    public void startHand(int dealerSeat) {
        dealerIndex = dealerSeat;
        stage = BettingStage.PREFLOP;
        currentBet = 0;
        minRaise = bigBlind;
        raiseCount = 0;
        currentActor = -1;
        communityCards.clear();
        bank.reset(players.size());

        for (BasePlayer player : players) {
            player.resetForHand();
        }

        deck.shuffle();
        postBlinds();
        dealHoleCards();

        // Номинальная ставка раунда равна большому блайнду, даже если
        // у игрока на BB не хватило фишек на полный блайнд.
        currentBet = bigBlind;
        minRaise = bigBlind;
        currentActor = nextActorAfter(bigBlindSeat);
    }

    public void startFlop() {
        stage = BettingStage.FLOP;
        dealCommunityCards(3);
        beginBettingRound();
    }

    public void startTurn() {
        stage = BettingStage.TURN;
        dealCommunityCards(1);
        beginBettingRound();
    }

    public void startRiver() {
        stage = BettingStage.RIVER;
        dealCommunityCards(1);
        beginBettingRound();
    }

    public int aliveCount() {
        int count = 0;
        for (BasePlayer player : players) {
            if (player.isInHand() && !player.hasFolded()) {
                ++count;
            }
        }
        return count;
    }

    public boolean isBettingRoundComplete() {
        if (aliveCount() <= 1) {
            return true;
        }

        for (BasePlayer player : players) {
            if (!player.isInHand() || player.hasFolded() || player.isAllIn()) {
                continue;
            }
            if (!player.hasActed()) {
                return false;
            }
            if (player.getCurrentBetInRound() != currentBet) {
                return false;
            }
        }
        return true;
    }

    public int getCurrentActor() { return currentActor; }
    public void setCurrentActor(int seat) { currentActor = seat; }

    public int getDealerIndex() { return dealerIndex; }
    public int getCurrentBet() { return currentBet; }
    public int getMinRaise() { return minRaise; }
    public int getBigBlind() { return bigBlind; }
    public int getSmallBlind() { return smallBlind; }
    public int getRaiseCount() { return raiseCount; }
    public BettingStage getStage() { return stage; }

    public void setCurrentBet(int value) { currentBet = value; }
    public void setMinRaise(int value) { minRaise = value; }
    public void incrementRaiseCount() { ++raiseCount; }

    public int pot() { return bank.total(); }
    public int contribution(int seat) { return bank.contribution(seat); }
    public List<Card> getCommunityCards() { return communityCards; }
    public Bank getBank() { return bank; }

    public void printState(boolean revealAll) {
        System.out.println("\n=== Стол | " + stage
                + " | Банк: " + bank.total()
                + " | Ставка раунда: " + currentBet + " ===");
        System.out.print("Общие карты: ");
        if (communityCards.isEmpty()) {
            System.out.println("(нет)");
        } else {
            for (Card card : communityCards) {
                System.out.print(card + " ");
            }
            System.out.println();
        }
        for (int i = 0; i < players.size(); ++i) {
            BasePlayer player = players.get(i);
            System.out.print("  [" + i + "] " + player.getName()
                    + " стек=" + player.getStack()
                    + " ставка=" + player.getCurrentBetInRound());
            if (i == dealerIndex) System.out.print(" (D)");
            if (i == currentActor) System.out.print(" <- ход");
            if (!player.isInHand()) {
                System.out.print(" [выбыл]");
            } else if (player.hasFolded()) {
                System.out.print(" [фолд]");
            } else if (player.isAllIn()) {
                System.out.print(" [олл-ин]");
            }
            if (player.isInHand() && !player.hasFolded()) {
                System.out.print(" карты: ");
                if (revealAll || player.isHuman()) {
                    for (Card card : player.getHand().cards()) {
                        System.out.print(card + " ");
                    }
                } else {
                    for (int c = 0; c < player.getHand().cards().size(); ++c) {
                        System.out.print("?? ");
                    }
                }
            }
            System.out.println();
        }
    }
}
