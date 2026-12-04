# Курсовой проект: Техасский Холдем (Java Edition)

Это Java-версия консольного симулятора спортивного Техасского Холдема, созданная в рамках лабораторных работ по курсу ООП (Лаб. 3–6).

## Требования
* **JDK 17 или новее** (проверено на JDK 25). В коде используются generics и pattern matching для `instanceof`.
* Проверить наличие: `java -version` и `javac -version`.

## Структура проекта
* `src/` — исходный код (классы `Card`, `Deck`, `Game`, иерархия игроков, `Chips`, `PlayerTable`, `Percent` и демонстрация).
* `src/Main.java` — точка входа в программу и демонстрация Лабораторной работы №6.

## Сборка и запуск

Откройте терминал в папке `JavaVersion` и выполните:

```bash
chcp 65001

# Компиляция исходников в папку out
javac -encoding UTF-8 src/*.java -d out

# Запуск программы
java -Dstdout.encoding=UTF-8 -cp out Main
```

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
