# Курсовой проект: Техасский Холдем (Java Edition)

Это Java-версия консольного симулятора спортивного Техасского Холдема, созданная в рамках лабораторных работ по курсу ООП (Лаб. 3–7).

## Требования
* **JDK 21 или новее** — для ЛР 7 используются `sealed interface`, `record` и pattern matching в `switch`. Проект проверен на JDK 25.
* Проверить наличие: `java -version` и `javac -version`.

## Структура проекта
* `src/` — исходный код (классы `Card`, `Deck`, `Game`, иерархия игроков, `Chips`, `PlayerTable`, `Percent` и демонстрация).
* `src/Main.java` — точка входа в программу и демонстрация ЛР 7.

## Сборка и запуск

Откройте терминал в папке `JavaVersion` и выполните:

```bash
chcp 65001

# Компиляция исходников в папку out
javac -encoding UTF-8 src/*.java -d out

# Запуск программы
java -Dstdout.encoding=UTF-8 -cp out Main
```

Можно и без папки `out`:

```bash
cd JavaVersion/src
javac -encoding UTF-8 *.java
java Main
```

---

## Лабораторная работа №6: статический полиморфизм

В Java нет перегрузки операторов, шаблонов и `friend`, поэтому те же идеи выражены средствами языка:

| C++ | Java |
|-----|------|
| `operator+`, `operator*` | методы `plus`, `times` |
| `operator==`, `<=>` | `equals`, `hashCode`, `compareTo` |
| `friend std::ostream& operator<<` | `toString()` |
| `friend`-доступ к полю | package-private метод `rawAmount()` |
| `template <typename T>` | generic-класс `PlayerTable<T>` |
| `template <typename T> concept` | `<T extends Number>` в `Percent.percent` |
| перегрузка функций | перегрузка методов `find(String)` / `find(int)` |

* `Chips` — неизменяемый класс-значение: `plus`, `times`, `equals`, `hashCode`, `compareTo`, `toString`.
* `ChipsFormatter` — демонстрирует доступ к package-private методу `rawAmount()` (аналог `friend`).
* `PlayerTable<T extends BasePlayer>` — обобщённый контейнер игроков с перегруженными `find` и обобщённым методом `takeAll<U extends T>`.
* `Percent.percent<T extends Number>` — обобщённый метод с ограничением на числовой тип.
* `BasePlayer.toString()` делегирует виртуальному `describe()`, поэтому вывод иерархии работает через базовый тип.

---

## Лабораторная работа №7: коллекции, Stream API и лямбды

| C++ (ЛР 7) | Java (ЛР 7) | Где |
|---|---|---|
| `std::array` | `T[]` | `ChipsUtils.BLINDS`, `Deck.ALL_RANKS`, `Deck.ALL_SUITS` |
| `std::vector` | `ArrayList` | `PlayerTable.players`, `Deck.cards` |
| `std::list` | `LinkedList` | `PlayerTable.waitlist` |
| `std::map` | `TreeMap` | `PlayerTable.winnings` |
| `std::span` | `List.subList` | `Main`, `ChipsUtils.sum` |
| `min_element` / `max_element` | `stream().min/max` | `PlayerTable.playerWithMinStack/MaxStack` |
| `find` / `find_if` | `stream().filter().findFirst()` | `PlayerTable.find` |
| `copy` / `copy_if` | `new ArrayList<>(...)`, `stream().filter().toList()` | `Main`, `PlayerTable.activePlayers` |
| `remove` / `remove_if` | `removeIf` | `PlayerTable.removeBusted`, `removeFromWaitlist` |
| `sort` | `List.sort(Comparator)` | `PlayerTable.sortByStackDescending`, `sortWaitlist` |
| `views::filter` | `stream().filter` | `Main` |
| `transform` / `views::transform` | `stream().map` | `PlayerTable.names`, `stacks` |
| `any_of` | `stream().anyMatch` | `PlayerTable.anyBusted` |
| `std::variant` + `std::visit` | `sealed interface` + `record` + `switch` | `PlayerDecision`, `DecisionUtils` |
| лямбда | лямбда-выражение | `PlayerTable`, `Main` |
| `std::function` в поле | `BiFunction` в поле | `BetPolicy` |
| обобщённая лямбда | обобщённый метод | `Main.printAll` |

### Новые файлы ЛР 7

* `src/ChipsUtils.java` — массив блайндов и `sum(List<Chips>)`.
* `src/PlayerDecision.java` — `sealed interface` действий игрока.
* `src/FoldAction.java`, `CheckAction.java`, `CallAction.java`, `RaiseAction.java`, `AllInAction.java` — `record`-варианты действий.
* `src/DecisionUtils.java` — обработка действий через `switch` по `sealed interface`.
* `src/BetPolicy.java` — поведение в поле `BiFunction`.
* `src/PlayerTable.java` — `ArrayList`, `LinkedList`, `TreeMap` и Stream API.
* `src/Main.java` — демонстрация коллекций, Stream API, `sealed interface`, лямбд и `BiFunction`.

### Особенности Java

* Лямбда захватывает только **эффективно финальные** переменные. Переменную,
  которую захватили, нельзя менять после создания лямбды — это ошибка компиляции.
  Обходной путь — хранить значение в массиве или объекте и менять его элемент.
* Обобщённых лямбд в Java нет: вместо них пишут обобщённый метод
  (`static <T> void printAll(Iterable<T> items)`).
* `sealed interface` перечисляет все допустимые варианты, поэтому `switch`
  проверяется компилятором на полноту — как `std::visit` в C++.
