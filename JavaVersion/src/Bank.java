import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Bank {
    private List<Integer> contributions = new ArrayList<>();
    private int total;

    public void reset(int playerCount) {
        contributions = new ArrayList<>(Collections.nCopies(playerCount, 0));
        total = 0;
    }

    public void addContribution(int seat, int amount) {
        if (seat < 0 || seat >= contributions.size() || amount <= 0) {
            return;
        }
        contributions.set(seat, contributions.get(seat) + amount);
        total += amount;
    }

    public void refund(int seat, int amount) {
        if (seat < 0 || seat >= contributions.size() || amount <= 0) {
            return;
        }
        int actual = Math.min(amount, contributions.get(seat));
        contributions.set(seat, contributions.get(seat) - actual);
        total -= actual;
    }

    public int total() {
        return total;
    }

    public int contribution(int seat) {
        if (seat < 0 || seat >= contributions.size()) {
            return 0;
        }
        return contributions.get(seat);
    }

    public List<SidePot> buildSidePots(List<Boolean> active) {
        List<Integer> levels = new ArrayList<>();
        for (int contribution : contributions) {
            if (contribution > 0) {
                levels.add(contribution);
            }
        }
        Collections.sort(levels);
        levels = levels.stream().distinct().toList();

        List<SidePot> pots = new ArrayList<>();
        int previous = 0;

        for (int level : levels) {
            int layer = level - previous;
            int contributors = 0;
            List<Integer> eligible = new ArrayList<>();

            for (int seat = 0; seat < contributions.size(); ++seat) {
                if (contributions.get(seat) >= level) {
                    ++contributors;
                    if (seat < active.size() && Boolean.TRUE.equals(active.get(seat))) {
                        eligible.add(seat);
                    }
                }
            }

            int amount = layer * contributors;
            if (amount > 0 && !eligible.isEmpty()) {
                pots.add(new SidePot(amount, List.copyOf(eligible)));
            }
            previous = level;
        }
        return pots;
    }
}
