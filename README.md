# Курсовой проект: Консольный симулятор Техасского Холдема

**Студент:** Щербаков Алексей Сергеевич  
**Группа:** Пи-52  
**Дисциплина:** Объектно-ориентированное программирование

## 📌 О проекте

Данный репозиторий содержит реализацию консольного симулятора игры в спортивный Техасский Холдем с интеллектуальными агентами-соперниками.

Проект разрабатывался в рамках курса ООП и охватывает следующие темы:

* Проектирование классов предметной области (Карта, Колода, Игра).
* Реализация связей **композиции** и **агрегации**.
* Управление памятью: от ручного (`new`/`delete`) до использования **умных указателей** (`std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`).
* Динамический полиморфизм: виртуальные методы, интерфейсы, стратегии, исключения.
* Статический полиморфизм: перегрузка функций и операторов, дружественные функции, шаблоны функций и классов, концепты C++20.
* Перенос объектной модели на язык с управляемой памятью (**Java**).

## 📂 Структура репозитория

Проект разделен на две независимые реализации одной и той же логики:

* 📁 **`CppVersion/`** — реализация проекта на языке **C++ (стандарт C++20)**.
* 📁 **`JavaVersion/`** — реализация проекта на языке **Java (JDK 21+)**.

### Новые файлы ЛР 6 (C++)

* `CppVersion/chips.hpp`, `CppVersion/chips.cpp` — значимый класс `Chips`; перегрузка `+`, `+=`, `*`, `*=`, `==`, `<=>`, friend-функция `operator<<`.
* `CppVersion/player_table.hpp` — шаблонный класс `PlayerTable<T>` с ограничением `std::derived_from<T, BasePlayer>`, перегрузкой `Find` и шаблонным методом `TakeAll<U>`.
* `CppVersion/statistics.hpp` — концепт `Numeric` и шаблонная функция `Percent<T>`.
* `CppVersion/base_player.hpp`, `CppVersion/base_player.cpp` — свободная функция `operator<<` для вывода иерархии через `BasePlayer&`.

### Новые файлы ЛР 7 (C++)

* `CppVersion/chips_utils.hpp` — `std::array` блайндов и `Sum(std::span<const Chips>)`.
* `CppVersion/player_decision.hpp` — `std::variant` действий игрока и обработка через `std::visit`.
* `CppVersion/bet_policy.hpp` — поведение в поле `std::function`.
* `CppVersion/player_table.hpp` — `std::vector`, `std::list`, `std::map` и алгоритмы STL.
* `CppVersion/main.cpp` — демонстрация контейнеров, алгоритмов, `std::variant`, лямбд и `std::function`.

### Новые файлы ЛР 7 (Java)

* `JavaVersion/src/ChipsUtils.java` — массив блайндов и `sum(List<Chips>)`.
* `JavaVersion/src/PlayerDecision.java` — `sealed interface` действий игрока.
* `JavaVersion/src/FoldAction.java`, `CheckAction.java`, `CallAction.java`, `RaiseAction.java`, `AllInAction.java` — `record`-варианты действий.
* `JavaVersion/src/DecisionUtils.java` — обработка действий через `switch` по `sealed interface`.
* `JavaVersion/src/BetPolicy.java` — поведение в поле `BiFunction`.
* `JavaVersion/src/PlayerTable.java` — `ArrayList`, `LinkedList`, `TreeMap` и Stream API.
* `JavaVersion/src/Main.java` — демонстрация коллекций, Stream API, `sealed interface`, лямбд и `BiFunction`.

---

## 🚀 Сборка и запуск

### C++ (папка `CppVersion`)

Для сборки потребуется компилятор с поддержкой **C++20** (например, `g++` / MinGW).

```bash
cd CppVersion

# Компиляция проекта
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_lab7

# Запуск
./holdem_lab7
```

Для Windows PowerShell:

```powershell
cd CppVersion
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_lab7.exe
.\holdem_lab7.exe
```

### Java (папка `JavaVersion`)

Для сборки потребуется **JDK 21+**: используются `sealed interface`, `record`
и pattern matching в `switch`.

```bash
cd JavaVersion/src

# Компиляция проекта
javac -encoding UTF-8 *.java

# Запуск
java Main
```

Для Windows PowerShell:

```powershell
cd JavaVersion\src
javac -encoding UTF-8 *.java
java Main
```