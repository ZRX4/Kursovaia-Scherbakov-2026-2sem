import java.util.ArrayList;
import java.util.List;

public class PlayerTable<T extends BasePlayer> {
    private final String name;
    private final List<T> players = new ArrayList<>();

    public PlayerTable(String name) {
        this.name = name;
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

    
    public Chips totalStack() {
        Chips total=new Chips(0);

        for (T player : players)
        {
            total=total.plus(new Chips(player.getStack()));
        }
        return total;
    }

    public T get(int index) {
        return players.get(index);
    }

    // Перегрузка методов: поиск по имени и по id
    public T find(String playerName) {
        for(T player: players)
        {
            if (player.getName().equals(playerName)){
                return player;
            }
        }
        return null;
    }

    public T find(int id) {
        for(T player: players)
        {
            if (player.getId()==id){
                return player;
            }
        }
        return null;
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(players);
        players.clear();
        return released;
    }

    // Обобщённый метод: U — наследник T
    public <U extends T> void takeAll(PlayerTable<U> other) {
        for (U player : other.releaseAll())
        {
            players.add(player);
        }
    }

    public String getName() {
        return name;
    }
}