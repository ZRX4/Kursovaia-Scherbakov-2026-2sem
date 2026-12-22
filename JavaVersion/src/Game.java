import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Locale;
import java.util.NoSuchElementException;
import java.util.Scanner;

public class Game {
    private final Table table = new Table(50, 100);
    private final ConsoleUI ui = new ConsoleUI();
    private final List<String> log = new ArrayList<>();
    private final Scanner scanner = new Scanner(System.in);
    private String menuMessage = "";
    private int handNumber = 0;
    private int dealerIndex = -1;

    public static void main(String[] args) {
        new Game().run();
    }

    public void run() {
        ui.initialize();

        while (true) {
            List<String> lines = new ArrayList<>();
            lines.add("1. Начать игру");
            lines.add("2. Выход");
            lines.add("");
            if (!menuMessage.isEmpty()) {
                lines.add(menuMessage);
                lines.add("");
            }
            lines.add("Блайнды: 50 / 100. Пять игроков: вы и четыре бота.");
            lines.add("Сумма захода выбирается перед началом игры.");

            ui.drawMenu("Спортивный Техасский Холдем", lines,
                    "Выберите пункт > ");

            int choice;
            try {
                choice = scanner.nextInt();
            } catch (NoSuchElementException e) {
                if (scanner.hasNextLine()) {
                    scanner.nextLine();
                }
                break;
            }

            if (choice == 2) {
                break;
            }
            if (choice != 1) {
                continue;
            }

            menuMessage = "";
            int startingStack = askStartingStack();
            if (startingStack < 0) {
                break;
            }
            runSession(startingStack);
        }

        ui.drawMenu("До свидания!", List.of(), "");
    }

    private void setupPlayers(int startingStack) {
        table.clearPlayers();

        table.addPlayer(new HumanPlayer("Вы", startingStack, scanner));

        BotPlayer aggressive = new BotPlayer("Бот-Агрессор", startingStack, "Aggressive");
        aggressive.setStrategy(new AggressiveStrategy());
        table.addPlayer(aggressive);

        BotPlayer passive = new BotPlayer("Бот-Пассив", startingStack, "Passive");
        passive.setStrategy(new PassiveStrategy());
        table.addPlayer(passive);

        BotPlayer aggressive2 = new BotPlayer("Бот-Агрессор-2", startingStack, "Aggressive");
        aggressive2.setStrategy(new AggressiveStrategy());
        table.addPlayer(aggressive2);

        BotPlayer passive2 = new BotPlayer("Бот-Пассив-2", startingStack, "Passive");
        passive2.setStrategy(new PassiveStrategy());
        table.addPlayer(passive2);
    }

    private int askStartingStack() {
        while (true) {
            ui.drawMenu(
                    "Главное меню: сумма захода",
                    List.of(
                            "Введите стартовый стек (минимум 100, максимум 1 000 000).",
                            "Одинаковый стек получают и вы, и боты.",
                            "Например: 1000"
                    ),
                    "Стартовый стек > ");

            int stack;
            try {
                stack = scanner.nextInt();
            } catch (NoSuchElementException e) {
                if (scanner.hasNextLine()) {
                    scanner.nextLine();
                }
                return -1;
            }
            if (stack >= 100 && stack <= 1_000_000) {
                return stack;
            }
        }
    }

    private void runSession(int startingStack) {
        setupPlayers(startingStack);

        handNumber = 0;
        dealerIndex = -1;
        log.clear();

        log("=== Спортивный Техасский Холдем ===");
        log("Стартовый стек: " + startingStack
                + "  Блайнды: " + table.getSmallBlind()
                + " / " + table.getBigBlind());
        draw();

        while (true) {
            if (table.playersWithChips() < 2) {
                menuMessage = "Недостаточно игроков с фишками. Возврат в главное меню.";
                break;
            }

            int nextDealer = table.nextSeatWithChips(dealerIndex);
            if (nextDealer < 0) {
                menuMessage = "Нет активного дилера. Возврат в главное меню.";
                break;
            }
            dealerIndex = nextDealer;

            playHand();

            BasePlayer human = table.players().stream()
                    .filter(BasePlayer::isHuman)
                    .findFirst()
                    .orElse(null);

            if (human == null || human.getStack() <= 0) {
                menuMessage = "Вы проиграли все фишки.";
                waitForMainMenu();
                break;
            }

            if (table.playersWithChips() < 2) {
                menuMessage = "Все соперники выбыли. Вы победили!";
                waitForMainMenu();
                break;
            }

            if (!continueSession()) {
                menuMessage = "Вы вышли из-за стола. Возврат в главное меню.";
                break;
            }
        }
    }

    private void playHand() {
        ++handNumber;
        log("=== Раздача #" + handNumber + " ===");

        table.startHand(dealerIndex);
        draw();

        playBettingRound();

        if (table.aliveCount() > 1) {
            table.startFlop();
            draw();
            playBettingRound();
        }

        if (table.aliveCount() > 1) {
            table.startTurn();
            draw();
            playBettingRound();
        }

        if (table.aliveCount() > 1) {
            table.startRiver();
            draw();
            playBettingRound();
        }

        finalizeHand();
        draw(table.aliveCount() > 1, -1, -1, "");
    }

    private void playBettingRound() {
        while (table.aliveCount() > 1 && !table.isBettingRoundComplete()) {
            int seat = table.getCurrentActor();
            if (seat < 0) {
                seat = table.nextActorAfter(table.getDealerIndex());
                if (seat < 0) {
                    break;
                }
                table.setCurrentActor(seat);
            }

            BasePlayer player = table.getPlayer(seat);
            if (player == null) {
                break;
            }

            if (player.isHuman()) {
                draw(false, -1, -1, "Ваш ход > ");
            } else {
                for (int remaining = 5; remaining >= 1; --remaining) {
                    draw(false, seat, remaining,
                            "Ход бота " + player.getName()
                                    + ": " + remaining + " с");
                    try {
                        Thread.sleep(1000);
                    } catch (InterruptedException e) {
                        Thread.currentThread().interrupt();
                    }
                }
            }

            PlayerDecision decision = player.chooseAction(table);
            String error = validateAction(seat, decision);

            if (error != null) {
                log("Действие отклонено: " + error);

                if (!player.isHuman()) {
                    int toCall = table.getCurrentBet() - player.getCurrentBetInRound();
                    decision = toCall == 0
                            ? new CheckAction()
                            : new FoldAction();
                } else {
                    continue;
                }
            }

            applyAction(seat, decision);

            if (table.aliveCount() <= 1 || table.isBettingRoundComplete()) {
                table.setCurrentActor(-1);
                break;
            }

            int next = table.nextActorAfter(seat);
            table.setCurrentActor(next);
            if (next < 0) {
                break;
            }
        }
    }

    private String validateAction(int seat, PlayerDecision decision) {
        BasePlayer player = table.getPlayer(seat);
        if (player == null) {
            return "нет такого игрока";
        }
        if (!player.isInHand() || player.hasFolded()) {
            return "игрок не участвует в раздаче";
        }
        if (player.isAllIn()) {
            return "игрок уже сделал олл-ин";
        }
        if (decision == null) {
            return "действие не задано";
        }

        int toCall = table.getCurrentBet() - player.getCurrentBetInRound();

        return switch (decision) {
            case FoldAction fold -> null;

            case CheckAction check -> {
                if (toCall != 0) {
                    yield "чек невозможен: нужно уравнять ставку";
                }
                yield null;
            }

            case CallAction call -> {
                if (toCall <= 0) {
                    yield "колл невозможен: ставки уже уравнены";
                }
                if (player.getStack() <= 0) {
                    yield "у игрока нет фишек";
                }
                yield null;
            }

            case RaiseAction raise -> {
                long rawAmount = raise.amount().getAmount();
                if (rawAmount <= Integer.MIN_VALUE || rawAmount > Integer.MAX_VALUE) {
                    yield "некорректная сумма рейза";
                }
                int amount = (int) rawAmount;
                int minTarget = table.getCurrentBet() + table.getMinRaise();
                if (amount <= table.getCurrentBet()) {
                    yield "рейз должен быть больше текущей ставки";
                }
                if (amount < minTarget) {
                    yield "минимальный рейз: " + minTarget;
                }
                int need = amount - player.getCurrentBetInRound();
                if (need <= 0 || need > player.getStack()) {
                    yield "недостаточно фишек для рейза";
                }
                yield null;
            }

            case AllInAction allIn -> {
                if (player.getStack() <= 0) {
                    yield "у игрока нет фишек";
                }
                yield null;
            }

            case InvalidAction invalid -> invalid.message() != null
                    ? invalid.message()
                    : "неизвестная команда";
        };
    }

    private void resetOthersActed(int actorSeat) {
        for (int i = 0; i < table.playerCount(); ++i) {
            BasePlayer player = table.getPlayer(i);
            if (i == actorSeat || player == null) {
                continue;
            }
            if (player.isInHand() && !player.hasFolded() && !player.isAllIn()) {
                player.setActed(false);
            }
        }
    }

    private void applyAction(int seat, PlayerDecision decision) {
        BasePlayer player = table.getPlayer(seat);
        if (player == null || decision == null) {
            return;
        }

        int toCall = table.getCurrentBet() - player.getCurrentBetInRound();
        int previousBet = table.getCurrentBet();

        switch (decision) {
            case FoldAction fold -> {
                player.setFolded(true);
                player.setActed(true);
                log("[" + player.getName() + "] фолд");
            }

            case CheckAction check -> {
                player.setActed(true);
                log("[" + player.getName() + "] чек");
            }

            case CallAction call -> {
                int amount = Math.min(toCall, player.getStack());
                int paid = table.putChips(seat, amount);
                player.setActed(true);
                String text = "[" + player.getName() + "] колл " + paid;
                if (paid < toCall) {
                    text += " (олл-ин)";
                }
                log(text);
            }

            case RaiseAction raise -> {
                int target = (int) raise.amount().getAmount();
                int add = target - player.getCurrentBetInRound();
                table.putChips(seat, add);
                table.setCurrentBet(target);
                table.setMinRaise(target - previousBet);
                table.incrementRaiseCount();
                player.setActed(true);
                resetOthersActed(seat);
                log("[" + player.getName() + "] рейз до " + target);
            }

            case AllInAction allIn -> {
                int oldPlayerBet = player.getCurrentBetInRound();
                int add = player.getStack();
                int newTotal = oldPlayerBet + add;
                table.putChips(seat, add);
                player.setActed(true);

                if (newTotal > previousBet) {
                    int raiseSize = newTotal - previousBet;
                    table.setCurrentBet(newTotal);
                    if (raiseSize >= table.getMinRaise()) {
                        table.setMinRaise(raiseSize);
                    }
                    table.incrementRaiseCount();
                    resetOthersActed(seat);
                }

                log("[" + player.getName() + "] олл-ин " + newTotal);
            }

            case InvalidAction invalid -> {
                // Некорректное действие не должно доходить до применения.
            }
        }
    }

    private void finalizeHand() {
        int count = table.playerCount();

        for (int i = 0; i < count; ++i) {
            int maxOther = 0;
            for (int j = 0; j < count; ++j) {
                if (j == i) {
                    continue;
                }
                maxOther = Math.max(maxOther, table.contribution(j));
            }
            int contribution = table.contribution(i);
            if (contribution > maxOther) {
                int excess = contribution - maxOther;
                table.refundUncalled(i, excess);
                BasePlayer player = table.getPlayer(i);
                if (player != null) {
                    log("Возврат " + excess + " фишек: " + player.getName());
                }
            }
        }

        int alive = table.aliveCount();

        if (alive == 1) {
            BasePlayer winner = null;
            for (int i = 0; i < count; ++i) {
                BasePlayer player = table.getPlayer(i);
                if (player != null && player.isInHand() && !player.hasFolded()) {
                    winner = player;
                    break;
                }
            }
            if (winner != null) {
                int pot = table.pot();
                winner.addChips(pot);
                log(winner.getName() + " забирает банк " + pot + " без вскрытия.");
            }
            return;
        }

        if (alive <= 0) {
            return;
        }

        List<Combination> combinations = new ArrayList<>(
                Collections.nCopies(count, (Combination) null));
        List<Boolean> active = new ArrayList<>(
                Collections.nCopies(count, Boolean.FALSE));

        for (int i = 0; i < count; ++i) {
            BasePlayer player = table.getPlayer(i);
            if (player == null || !player.isInHand() || player.hasFolded()) {
                continue;
            }
            active.set(i, Boolean.TRUE);
            combinations.set(i, player.getHand()
                    .findBestCombination(table.getCommunityCards()));
        }

        List<SidePot> pots = table.getBank().buildSidePots(active);

        for (int potIndex = 0; potIndex < pots.size(); ++potIndex) {
            SidePot pot = pots.get(potIndex);
            if (pot.eligible().isEmpty()) {
                continue;
            }

            int bestSeat = pot.eligible().get(0);
            for (int seat : pot.eligible()) {
                if (combinations.get(seat).compare(combinations.get(bestSeat)) > 0) {
                    bestSeat = seat;
                }
            }

            List<Integer> winners = new ArrayList<>();
            for (int seat : pot.eligible()) {
                if (combinations.get(seat).compare(combinations.get(bestSeat)) == 0) {
                    winners.add(seat);
                }
            }

            int share = pot.amount() / winners.size();
            int remainder = pot.amount() % winners.size();

            for (int w = 0; w < winners.size(); ++w) {
                int seat = winners.get(w);
                int prize = share + (w < remainder ? 1 : 0);
                BasePlayer player = table.getPlayer(seat);
                if (player != null) {
                    player.addChips(prize);
                    log("Банк " + (potIndex + 1) + " (" + pot.amount() + "): "
                            + player.getName() + " +" + prize);
                }
            }
        }
    }

    private boolean continueSession() {
        draw(table.aliveCount() > 1, -1, -1,
                "Следующая раздача? (y/n) > ");
        if (!scanner.hasNext()) {
            return false;
        }
        String answer = scanner.next();
        return isYes(answer);
    }

    private void waitForMainMenu() {
        while (true) {
            ui.drawMenu(
                    "Игра завершена",
                    List.of(
                            menuMessage,
                            "",
                            "1. Перейти в главное меню"
                    ),
                    "Нажмите 1 > ");

            int choice;
            try {
                choice = scanner.nextInt();
            } catch (NoSuchElementException e) {
                if (scanner.hasNextLine()) {
                    scanner.nextLine();
                }
                return;
            }
            if (choice == 1) {
                return;
            }
        }
    }

    private static boolean isYes(String value) {
        String lower = value.toLowerCase(Locale.ROOT);
        return lower.equals("y") || lower.equals("yes")
                || lower.equals("д") || lower.equals("да");
    }

    private void log(String message) {
        if (message == null || message.isEmpty()) {
            return;
        }
        log.add(message);
        while (log.size() > 4) {
            log.remove(0);
        }
    }

    private void draw() {
        draw(false, -1, -1, "");
    }

    private void draw(boolean revealAll, int timerSeat, int timer, String prompt) {
        ui.draw(table, log, revealAll, timerSeat, timer, prompt);
    }
}
