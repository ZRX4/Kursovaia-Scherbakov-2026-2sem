public interface BettingStrategy {
    PlayerDecision chooseAction(BasePlayer player, Table table);

    String name();

    // Совместимость с демонстрацией лабораторной работы №7
    int calculateBet(int currentBet, int stack);
}
