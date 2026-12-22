import java.util.List;

public class ConsoleUI {
    private static final String RESET = "\u001b[0m";
    private static final String GREEN = "\u001b[92m";
    private static final String CYAN = "\u001b[96m";
    private static final String DIM = "\u001b[90m";

    private static final int[][] PLAYER_POSITIONS = {
        { 46, 16 }, // 0: человек, низ
        { 2,  8  }, // 1: слева
        { 6,  1  }, // 2: сверху слева
        { 82, 1  }, // 3: сверху справа
        { 86, 8  }  // 4: справа
    };

    public void initialize() {
        System.out.print("\u001b[?25h");
        System.out.flush();
    }

    private static String moveTo(int row, int col) {
        return "\u001b[" + row + ";" + col + "H";
    }

    private static String prettyCard(Card card) {
        int rankValue = card.getRank().getValue();
        if (rankValue < 2 || rankValue > 14) {
            return "?";
        }
        String rank = card.getRank().getShortName();
        Suit suit = card.getSuit();
        if (suit == null || suit == Suit.UNKNOWN) {
            return "?";
        }
        return rank + suit.getSymbol();
    }

    private static String stageName(BettingStage stage) {
        return switch (stage) {
            case PREFLOP -> "Префлоп";
            case FLOP -> "Флоп";
            case TURN -> "Тёрн";
            case RIVER -> "Ривер";
            case SHOWDOWN -> "Вскрытие";
        };
    }

    private static String playerCards(BasePlayer player, boolean revealAll) {
        boolean folded = player.hasFolded();
        boolean visible = player.isHuman()
                || (revealAll && player.isInHand() && !folded);

        StringBuilder line = new StringBuilder("|");
        List<Card> cards = player.getHand().cards();
        for (int i = 0; i < 2; ++i) {
            if (visible && i < cards.size()) {
                line.append(" ").append(prettyCard(cards.get(i))).append(" |");
            } else {
                line.append(" ? |");
            }
        }
        return line.toString();
    }

    private static String playerCombination(BasePlayer player, Table table,
                                            boolean revealAll) {
        if (!player.isInHand() || player.getHand().cards().isEmpty()) {
            return "—";
        }
        if (player.hasFolded() && !player.isHuman()) {
            return "—";
        }
        if (player.isHuman() || revealAll) {
            return player.getHand()
                    .findBestCombination(table.getCommunityCards())
                    .describe();
        }
        return "???";
    }

    private static String playerTurnLabel(BasePlayer player, boolean current,
                                          int timerSeat, int timer) {
        if (!player.isInHand()) return "выбыл";
        if (player.hasFolded()) return "фолд";
        if (player.isAllIn()) return "олл-ин";
        if (current) {
            if (timerSeat >= 0 && timer >= 0) {
                return "ход " + timer + "с";
            }
            return "ходит";
        }
        return "ожидает";
    }

    private static void drawPlayer(StringBuilder out, Table table, int seat,
                                   boolean revealAll, int timerSeat, int timer) {
        BasePlayer player = table.getPlayer(seat);
        if (player == null) {
            return;
        }

        int col = PLAYER_POSITIONS[seat][0];
        int row = PLAYER_POSITIONS[seat][1];
        boolean current = table.getCurrentActor() == seat || timerSeat == seat;

        if (current) {
            out.append(moveTo(row, Math.max(1, col - 2)))
                    .append(GREEN).append("▶").append(RESET);
        } else {
            out.append(moveTo(row, Math.max(1, col - 2))).append(" ");
        }

        out.append(moveTo(row, col))
                .append(playerCards(player, revealAll));

        String stackBet = "Стек: " + player.getStack()
                + "  Ставка: " + player.getCurrentBetInRound();
        out.append(moveTo(row + 1, col)).append(stackBet);

        String turn = playerTurnLabel(player, current, timerSeat, timer);
        StringBuilder nameTurn = new StringBuilder("Имя: ").append(player.getName());
        if (seat == table.getDealerIndex()) {
            nameTurn.append(" (D)");
        }
        nameTurn.append("  ");
        if (current) {
            nameTurn.append(GREEN).append("Ход: ").append(turn).append(RESET);
        } else {
            nameTurn.append("Ход: ").append(turn);
        }
        out.append(moveTo(row + 2, col)).append(nameTurn);

        String combination = playerCombination(player, table, revealAll);
        out.append(moveTo(row + 3, col))
                .append("Комбинация: ").append(combination);
    }

    public void draw(Table table, List<String> log, boolean revealAll,
                     int timerSeat, int timer, String prompt) {
        StringBuilder out = new StringBuilder();
        out.append("\u001b[2J\u001b[H");

        int playerCount = Math.min(table.playerCount(), 5);
        for (int seat = 0; seat < playerCount; ++seat) {
            drawPlayer(out, table, seat, revealAll, timerSeat, timer);
        }

        String topBorder = " ." + "_".repeat(43) + ". ";
        String bottomBorder = " '" + "-".repeat(43) + "' ";
        out.append(moveTo(6, 37)).append(DIM).append(topBorder).append(RESET);
        for (int row = 7; row <= 12; ++row) {
            out.append(moveTo(row, 37)).append(DIM).append("|").append(RESET);
            out.append(moveTo(row, 83)).append(DIM).append("|").append(RESET);
        }
        out.append(moveTo(13, 37)).append(DIM).append(bottomBorder).append(RESET);

        out.append(moveTo(7, 40))
                .append("Банк: ").append(table.pot())
                .append("  Ставка: ").append(table.getCurrentBet())
                .append("  Этап: ").append(stageName(table.getStage()));

        StringBuilder board = new StringBuilder("|");
        List<Card> community = table.getCommunityCards();
        for (int i = 0; i < 5; ++i) {
            if (i < community.size()) {
                board.append(" ").append(prettyCard(community.get(i))).append(" |");
            } else {
                board.append(" ? |");
            }
        }
        out.append(moveTo(9, 40)).append(CYAN).append(board).append(RESET);
        out.append(moveTo(10, 40)).append(DIM).append("Общие карты").append(RESET);

        int start = Math.max(0, log.size() - 4);
        for (int row = 0; row < 4; ++row) {
            out.append(moveTo(21 + row, 1)).append("\u001b[K");
            int index = start + row;
            if (index < log.size()) {
                out.append(log.get(index));
            }
        }

        out.append(moveTo(25, 1)).append("\u001b[K")
                .append(DIM)
                .append("Команды: fold | check | call | raise <итоговая ставка раунда> | allin")
                .append(RESET);
        out.append(moveTo(26, 1)).append("\u001b[K");
        if (prompt != null && !prompt.isEmpty()) {
            out.append(prompt);
        }

        System.out.print(out);
        System.out.flush();
    }

    public void drawMenu(String title, List<String> lines, String prompt) {
        StringBuilder out = new StringBuilder();
        out.append("\u001b[2J\u001b[H");
        out.append(moveTo(7, 42)).append(CYAN).append(title).append(RESET);
        for (int i = 0; i < lines.size(); ++i) {
            out.append(moveTo(11 + i, 34)).append(lines.get(i));
        }
        out.append(moveTo(26, 1)).append("\u001b[K");
        if (prompt != null && !prompt.isEmpty()) {
            out.append(prompt);
        }
        System.out.print(out);
        System.out.flush();
    }
}
