# Лабораторная работа 7 — C++

Контейнеры STL, алгоритмы, представления `std::views`, `std::variant`,
лямбда-функции и `std::function` в поле объекта.

## Что реализовано

| Требование | Где в проекте |
|---|---|
| `std::array` | `BLINDS` в `chips_utils.hpp`; `SUITS` и `RANKS` в `deck.cpp` |
| `std::vector` | `std::vector<std::unique_ptr<BasePlayer>>` в `PlayerTable`; колода; ставки |
| `std::list` | лист ожидания `m_waitlist` в `PlayerTable` |
| `std::map` | выигрыши `m_winnings` в `PlayerTable` |
| `std::span` | `Sum(std::span<const Chips>)` в `chips_utils.hpp` |
| Базовый и производный классы в контейнере | `HumanPlayer` и `BotPlayer` в `PlayerTable<BasePlayer>` |
| `min_element` / `max_element` | `PlayerWithMinStack` / `PlayerWithMaxStack` |
| `find` / `find_if` | `IsWaiting` / `Find` |
| `copy` / `copy_if` | копирование листа ожидания / `ActivePlayers` |
| `remove` + `erase` | `std::erase` для листа ожидания |
| `remove_if` + `erase` | `std::erase_if` в `RemoveBusted` |
| `sort` | `SortByStackDescending`; `list::sort` в `SortWaitlist` |
| `views::filter` / `views::transform` | вывод игроков с большим стеком в `main.cpp` |
| `transform` | `Names` / `Stacks` |
| `any_of` | `AnyBusted` |
| `std::variant` + `std::visit` | `player_decision.hpp` |
| Захваты лямбд | блок `Lambda captures` в `main.cpp` |
| `[this]` | `CountAboveBigBlind` |
| `std::function` в поле | `BetPolicy` в `bet_policy.hpp` |
| Обобщённая лямбда | `printAll` в `main.cpp`; `TotalAmount` в `player_decision.hpp` |

## Структура

- `card.hpp`, `card.cpp` — карта;
- `deck.hpp`, `deck.cpp` — колода; сборка из `std::array` мастей и рангов;
- `chips.hpp`, `chips.cpp` — фишки;
- `chips_utils.hpp` — блайнды, `Sum(std::span<const Chips>)`;
- `base_player.hpp`, `base_player.cpp` — база иерархии игроков;
- `human_player.hpp`, `human_player.cpp` — человек;
- `bot_player.hpp`, `bot_player.cpp` — бот;
- `player_table.hpp` — контейнеры и алгоритмы над игроками;
- `player_decision.hpp` — `std::variant` действий и `std::visit`;
- `bet_policy.hpp` — поведение в поле `std::function`;
- `main.cpp` — демонстрация всех требований ЛР 7.

## Сборка и запуск

C++20, без `new` и `delete`, сборка из командной строки.

```bash
cd CppVersion
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_lab7
./holdem_lab7
```

Для Windows PowerShell:

```powershell
cd CppVersion
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_lab7.exe
.\holdem_lab7.exe
```

---

# Курсовая работа — C++ (ветка `coursework-cpp`)

Консольный симулятор спортивного Техасского Холдема: один человек и четыре бота,
блайнды, четыре раунда торговли, проверка действий, оценка комбинаций, вскрытие,
основной и побочные банки, выбывание игроков.

## Файлы курсовой

- `poker_action.hpp` — `ActionType` и `Action`;
- `combination.hpp`, `combination.cpp` — оценка и сравнение комбинаций;
- `hand.hpp`, `hand.cpp` — рука игрока и лучшая комбинация из 7 карт;
- `bank.hpp`, `bank.cpp` — взносы, основной и побочные банки;
- `table.hpp`, `table.cpp` — стол, блайнды, общие карты, очередь хода;
- `base_player.hpp/.cpp` — общее состояние игрока в раздаче;
- `human_player.hpp/.cpp` — ввод хода человеком;
- `bot_player.hpp/.cpp` — бот и выбор хода по стратегии;
- `i_betting_strategy.hpp`, `betting_strategies.hpp/.cpp` — стратегии ботов;
- `game.hpp`, `game.cpp` — управление раздачей, торговлей и распределением банка;
- `console_ui.hpp`, `console_ui.cpp` — отрисовка стола в ANSI-терминале: игроки по кругу, карты, банк, комбинации, зелёная метка хода;
- `main.cpp` — запуск игры.

## Интерфейс

- окно терминала рекомендуется не меньше **120 × 30**;
- игроки расположены по кругу: человек внизу, четыре бота сверху и по бокам;
- карты выводятся в виде `| K♦ | J♦ |`, неизвестные — `| ? | ? |`;
- в центре — стол с рамкой из `|`, `_` и `-`, внутри — общие карты, банк, ставка и этап;
- текущий игрок отмечен ярко-зелёным `▶` и зелёной строкой хода;
- ход бота длится 5 секунд с обратным отсчётом;
- экран перерисовывается целиком без прокрутки (ANSI `\x1b[2J\x1b[H`);
- перед игрой открывается главное меню: «Начать игру» / «Выход», затем выбор стартового стека;
- при поражении (стек игрока стал 0) или выходе из сессии программа возвращается в главное меню, а не завершается.

## Сборка и запуск

```bash
cd CppVersion
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_coursework
./holdem_coursework
```

Для Windows PowerShell:

```powershell
cd CppVersion
g++ -std=c++20 -Wall -Wextra *.cpp -o holdem_coursework.exe
chcp 65001
.\holdem_coursework.exe
```

Команды хода человека: `fold`, `check`, `call`, `raise <итоговая ставка раунда>`, `allin`.

