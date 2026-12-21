import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.function.Predicate;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== Lab 7 (Java): collections, streams and lambdas ===\n");

        // 1. array + List.subList
        System.out.println("--- 1. array and List.subList ---");
        System.out.println("small blind = " + ChipsUtils.BLINDS[0]);
        System.out.println("big blind   = " + ChipsUtils.BLINDS[1]);
        System.out.println("sum(BLINDS) = "
                + ChipsUtils.sum(Arrays.asList(ChipsUtils.BLINDS)));
        System.out.println("sum(first 1) = "
                + ChipsUtils.sum(Arrays.asList(ChipsUtils.BLINDS).subList(0, 1)));

        List<Chips> bets = new ArrayList<>(List.of(
                new Chips(100),
                new Chips(200),
                new Chips(300)
        ));
        System.out.println("sum(bets) = " + ChipsUtils.sum(bets));
        System.out.println("sum(first 2 bets) = " + ChipsUtils.sum(bets.subList(0, 2)));
        System.out.println();

        // 2. ArrayList + polymorphism
        System.out.println("--- 2. ArrayList<BasePlayer> ---");
        PlayerTable<HumanPlayer> humans = new PlayerTable<>("Humans");
        humans.add(new HumanPlayer("Ivan", 500));
        humans.add(new HumanPlayer("Petr", 0));

        PlayerTable<BotPlayer> bots = new PlayerTable<>("Bots");
        BotPlayer bot = new BotPlayer("Alpha", 1000, "Tight");
        bot.setStrategy(new AggressiveStrategy());
        bots.add(bot);

        PlayerTable<BasePlayer> all = new PlayerTable<>("Main table", 500);
        all.takeAll(humans);
        all.takeAll(bots);

        System.out.println("all.size() = " + all.size());
        System.out.println("humans after takeAll = " + humans.size());
        System.out.println("bots after takeAll   = " + bots.size());
        System.out.println("Players through BasePlayer:");
        all.players().forEach(player -> System.out.println("  " + player));
        System.out.println();

        // 3. LinkedList: waitlist
        System.out.println("--- 3. LinkedList: waitlist ---");
        all.addToWaitlist("Sidorova");
        all.addToWaitlist("Kozlov");
        all.addToWaitlist("Petrov");

        System.out.println("isWaiting(Petrov) = " + all.isWaiting("Petrov"));
        all.sortWaitlist();
        System.out.println("Waitlist after sort: " + String.join(" ", all.waitlist()));
        System.out.println("remove Kozlov = " + all.removeFromWaitlist("Kozlov"));
        System.out.println("remove Kozlov again = " + all.removeFromWaitlist("Kozlov"));
        System.out.println("waitlist size = " + all.waitlistSize());

        List<String> waitingCopy = new ArrayList<>(all.waitlist());
        System.out.println("waitlist copy size = " + waitingCopy.size());
        System.out.println();

        // 4. TreeMap: winnings
        System.out.println("--- 4. TreeMap: winnings ---");
        all.addWinnings("Ivan", new Chips(150));
        all.addWinnings("Alpha", new Chips(300));
        all.addWinnings("Ivan", new Chips(50));

        System.out.println("Ivan winnings = " + all.winningsOf("Ivan"));
        System.out.println("Kozlov winnings = " + all.winningsOf("Kozlov"));
        System.out.println("has Kozlov winnings = " + all.hasWinnings("Kozlov"));
        all.winnings().forEach((playerName, amount) ->
                System.out.println(playerName + ": " + amount));
        System.out.println();

        // 5. Stream API algorithms
        System.out.println("--- 5. Stream API algorithms ---");
        System.out.println("all.size() = " + all.size());
        System.out.println("all.totalStack() = " + all.totalStack());
        System.out.println("anyBusted() = " + all.anyBusted());

        BasePlayer petr = all.find("Petr");
        if (petr != null) {
            System.out.println("find Petr: " + petr);
        }

        BasePlayer alpha = all.find("Alpha");
        if (alpha != null) {
            int alphaId = alpha.getId();
            BasePlayer byId = all.find(alphaId);
            if (byId != null) {
                System.out.println("find by id " + alphaId + ": " + byId);
            }
        }

        BasePlayer richest = all.playerWithMaxStack();
        if (richest != null) {
            System.out.println("max stack: " + richest);
        }

        BasePlayer poorest = all.playerWithMinStack();
        if (poorest != null) {
            System.out.println("min stack: " + poorest);
        }

        System.out.println("countAboveBigBlind() = " + all.countAboveBigBlind());
        System.out.println("names: " + String.join(", ", all.names()));
        System.out.println("stacks: " + all.stacks());

        List<BasePlayer> active = all.activePlayers();
        System.out.println("active players (filter): " + active.size());
        active.forEach(player -> System.out.println("  " + player));

        List<String> richNames = all.players().stream()
                .filter(player -> player.getStack() > 500)
                .map(BasePlayer::getName)
                .toList();
        System.out.println("rich names (>500): " + String.join(" ", richNames));

        all.sortByStackDescending();
        System.out.println("after sort by stack desc:");
        all.players().forEach(player -> System.out.println("  " + player));

        int removed = all.removeBusted();
        System.out.println("removed busted: " + removed);
        System.out.println("all.size() after removal = " + all.size());
        System.out.println("anyBusted() after removal = " + all.anyBusted());
        System.out.println();

        // 6. sealed interface + records + switch
        System.out.println("--- 6. sealed interface: player decisions ---");
        List<PlayerDecision> decisions = List.of(
                new FoldAction(),
                new CheckAction(),
                new CallAction(),
                new RaiseAction(new Chips(200)),
                new AllInAction(new Chips(1000))
        );

        decisions.forEach(decision -> System.out.println(DecisionUtils.describe(decision)));
        System.out.println("total amount = " + DecisionUtils.totalAmount(decisions));

        PlayerDecision changing = new FoldAction();
        System.out.println("before: " + DecisionUtils.describe(changing));
        changing = new RaiseAction(new Chips(300));
        System.out.println("after:  " + DecisionUtils.describe(changing));

        if (decisions.get(3) instanceof RaiseAction raise) {
            System.out.println("raise amount = " + raise.amount());
        }
        System.out.println();

        // 7. Lambda capture: effectively final
        System.out.println("--- 7. Lambda capture ---");
        int threshold = 500;
        Predicate<BasePlayer> byValue = player -> player.getStack() > threshold;
        System.out.println("threshold = " + threshold);
        System.out.println("players above threshold = "
                + all.players().stream().filter(byValue).count());
        // threshold = 100; // compile error: threshold is not effectively final

        int[] limit = { 500 };
        Predicate<BasePlayer> byArray = player -> player.getStack() > limit[0];
        System.out.println("limit = " + limit[0] + ", count = "
                + all.players().stream().filter(byArray).count());
        limit[0] = 100;
        System.out.println("limit changed to " + limit[0] + ", count = "
                + all.players().stream().filter(byArray).count());
        System.out.println();

        // 8. BiFunction in a field
        System.out.println("--- 8. BiFunction in a field ---");
        BetPolicy policy = new BetPolicy((currentBet, stack) ->
                new Chips(Math.min(currentBet.getAmount() * 2, stack)));
        System.out.println("aggressive policy: " + policy.decide(new Chips(100), 1000));

        policy.setRule((currentBet, stack) -> currentBet);
        System.out.println("passive policy: " + policy.decide(new Chips(100), 1000));

        AggressiveStrategy aggressive = new AggressiveStrategy();
        PassiveStrategy passive = new PassiveStrategy();
        System.out.println("AggressiveStrategy: " + aggressive.calculateBet(100, 1000));
        System.out.println("PassiveStrategy: " + passive.calculateBet(100, 1000));
        System.out.println();

        // 9. Generic method instead of generic lambda
        System.out.println("--- 9. Generic method ---");
        printAll(Arrays.asList(ChipsUtils.BLINDS));
        printAll(all.waitlist());
        printAll(all.names());
        printAll(all.stacks());
    }

    private static <T> void printAll(Iterable<T> items) {
        items.forEach(item -> System.out.print(item + "; "));
        System.out.println();
    }
}
