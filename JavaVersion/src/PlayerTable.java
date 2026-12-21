import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class PlayerTable<T extends BasePlayer> {
    private final String name;
    private final int bigBlind;

    private final List<T> players = new ArrayList<>();
    private final LinkedList<String> waitlist = new LinkedList<>();
    private final TreeMap<String, Chips> winnings = new TreeMap<>();

    public PlayerTable(String name) {
        this(name, 100);
    }

    public PlayerTable(String name, int bigBlind) {
        this.name = name;
        this.bigBlind = bigBlind;
    }

    public void add(T player) {
        players.add(player);
    }

    public int size() {
        return players.size();
    }

    public boolean isEmpty() {
        return players.isEmpty();
    }

    public T get(int index) {
        return players.get(index);
    }

    public List<T> players() {
        return Collections.unmodifiableList(players);
    }

    public Chips totalStack() {
        return players.stream()
                .map(player -> new Chips(player.getStack()))
                .reduce(new Chips(0), Chips::plus);
    }

    public T find(String playerName) {
        return players.stream()
                .filter(player -> player.getName().equals(playerName))
                .findFirst()
                .orElse(null);
    }

    public T find(int id) {
        return players.stream()
                .filter(player -> player.getId() == id)
                .findFirst()
                .orElse(null);
    }

    public T playerWithMaxStack() {
        return players.stream()
                .max(Comparator.comparingInt(BasePlayer::getStack))
                .orElse(null);
    }

    public T playerWithMinStack() {
        return players.stream()
                .min(Comparator.comparingInt(BasePlayer::getStack))
                .orElse(null);
    }

    public int countAboveBigBlind() {
        return (int) players.stream()
                .filter(player -> player.getStack() > bigBlind)
                .count();
    }

    public List<T> activePlayers() {
        return players.stream()
                .filter(player -> player.getStack() > 0)
                .toList();
    }

    public List<String> names() {
        return players.stream()
                .map(BasePlayer::getName)
                .toList();
    }

    public List<Chips> stacks() {
        return players.stream()
                .map(player -> new Chips(player.getStack()))
                .toList();
    }

    public void sortByStackDescending() {
        players.sort(Comparator.comparingInt(BasePlayer::getStack).reversed());
    }

    public int removeBusted() {
        int before = players.size();
        players.removeIf(player -> player.getStack() <= 0);
        return before - players.size();
    }

    public boolean anyBusted() {
        return players.stream()
                .anyMatch(player -> player.getStack() <= 0);
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(players);
        players.clear();
        return released;
    }

    public <U extends T> void takeAll(PlayerTable<U> other) {
        players.addAll(other.releaseAll());
    }

    public void addToWaitlist(String playerName) {
        waitlist.add(playerName);
    }

    public boolean isWaiting(String playerName) {
        return waitlist.contains(playerName);
    }

    public boolean removeFromWaitlist(String playerName) {
        return waitlist.removeIf(playerName::equals);
    }

    public void sortWaitlist() {
        waitlist.sort(Comparator.naturalOrder());
    }

    public int waitlistSize() {
        return waitlist.size();
    }

    public List<String> waitlist() {
        return Collections.unmodifiableList(waitlist);
    }

    public void addWinnings(String playerName, Chips amount) {
        winnings.merge(playerName, amount, Chips::plus);
    }

    public Chips winningsOf(String playerName) {
        return winnings.getOrDefault(playerName, new Chips(0));
    }

    public boolean hasWinnings(String playerName) {
        return winnings.containsKey(playerName);
    }

    public Map<String, Chips> winnings() {
        return Collections.unmodifiableMap(winnings);
    }

    public String getName() {
        return name;
    }
}
