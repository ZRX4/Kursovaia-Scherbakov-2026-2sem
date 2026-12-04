public class Main {
    public static void main(String[] args) {
        System.out.println("=== Lab 6 (Java): static polymorphism ===\n");

        // 1. Chips: методы вместо операторов
        System.out.println("--- 1. Chips: methods instead of operators ---");
        Chips bigBlind = new Chips(100);
        Chips smallBlind = new Chips(50);

        Chips pot = smallBlind.plus(bigBlind).plus(new Chips(150));

        System.out.println("bigBlind = " + bigBlind);
        System.out.println("smallBlind = " + smallBlind);
        System.out.println("pot = smallBlind.plus(bigBlind).plus(150) = " + pot);
        System.out.println("bigBlind.times(3) = " + bigBlind.times(3));
        System.out.println("smallBlind.compareTo(bigBlind) = "
                + smallBlind.compareTo(bigBlind));
        System.out.println("bigBlind.equals(new Chips(100)) = "
                + bigBlind.equals(new Chips(100)));
        System.out.println("ChipsFormatter: " + ChipsFormatter.format(pot));
        System.out.println();

        // 2. PlayerTable<T extends BasePlayer>
        System.out.println("--- 2. PlayerTable<T extends BasePlayer> ---");
        PlayerTable<HumanPlayer> humans = new PlayerTable<>("Humans");
        humans.add(new HumanPlayer("Ivan", 500));

        PlayerTable<BotPlayer> bots = new PlayerTable<>("Bots");
        BotPlayer bot = new BotPlayer("Alpha", 1000, "Tight");
        bot.setStrategy(new AggressiveStrategy());
        bots.add(bot);

        System.out.println("humans.size() = " + humans.size());
        System.out.println("bots.size() = " + bots.size());
        System.out.println("humans.totalStack() = " + humans.totalStack());

        HumanPlayer byName = humans.find("Ivan");
        if (byName != null) {
            System.out.println("find by name: " + byName);
        }

        int ivanId = humans.get(0).getId();
        HumanPlayer byId = humans.find(ivanId);
        if (byId != null) {
            System.out.println("find by id " + ivanId + ": " + byId);
        }
        System.out.println();

        // 3. takeAll и вывод через BasePlayer
        System.out.println("--- 3. takeAll and BasePlayer output ---");
        PlayerTable<BasePlayer> all = new PlayerTable<>("All players");
        all.takeAll(humans);
        all.takeAll(bots);

        System.out.println("all.size() = " + all.size());
        System.out.println("humans.size() = " + humans.size());
        System.out.println("bots.size() = " + bots.size());
        System.out.println("all.totalStack() = " + all.totalStack());

        for (int i = 0; i < all.size(); i++) {
            BasePlayer player = all.get(i);
            System.out.println("all[" + i + "] = " + player);
        }

        BasePlayer found = all.find("Alpha");
        if (found != null) {
            System.out.println("find Alpha: " + found);
        }
        System.out.println();

        // 4. Percent<T extends Number>
        System.out.println("--- 4. Percent<T extends Number> ---");
        long total = all.totalStack().getAmount();
        long ivanStack = all.get(0).getStack();

        System.out.println("percent(ivanStack, total) = "
                + Percent.percent(ivanStack, total) + "%");
        System.out.println("percent(1.5, 6.0) = "
                + Percent.percent(1.5, 6.0) + "%");

    }
}