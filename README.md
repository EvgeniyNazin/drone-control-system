# Лабораторная работа №6
## Тема: Статический полиморфизм. Перегрузка. Дружественные функции. Шаблоны и концепты.

**Студент:** Назин Е.П., группа ПИ-53  
**Преподаватель:** Рахманин Д.С.  
**Дисциплина:** Объектно-ориентированное программирование  
**Семестр:** 3

---

## Описание

Работа продолжает ЛР 5. Если в ЛР 5 версия метода выбиралась во время работы программы
(динамический полиморфизм), то здесь версия кода выбирается при компиляции —
по типам аргументов: перегрузка функций и операторов, дружественные функции,
шаблоны функций и классов с концептами (C++) и обобщения (C#).

Работа состоит из двух частей:
- **Часть 1 (C++)** — перегрузка `FindDrone`, класс `Credits` с перегруженными операторами,
  `friend operator<<`, шаблонная функция с концептом `Numeric`, шаблонный класс `DroneFleet<T>`
  с ограничением `std::derived_from` и шаблонным методом `TakeAll<U>`.
- **Часть 2 (C#)** — перегрузка методов, `struct Rubles` с перегрузкой операторов поверх
  `Equals`/`GetHashCode`, обобщённый класс `DroneFleet<T>` с ограничением `where T : BaseDrone`,
  обобщённый метод `BatteryPercent<T>` с ограничением `where T : INumber<T>` (.NET 7+).

---

## Что нового по сравнению с ЛР 5

| Механизм | C++ | C# |
|---|---|---|
| Перегрузка функций | `Mission::FindDrone(name)` / `FindDrone(id)` | `BaseDrone.FindDrone(fleet, name)` / `(fleet, id)` |
| Значимый класс (деньги) | `Credits`: `+`, `+=`, `-`, `-=`, `*`, `==`, `<=>` | `Rubles`: `+`, `-`, `*`, `==`, `!=`, `<`, `>` + `Equals`/`GetHashCode` |
| Вывод в поток | `friend operator<<` для `Credits` (доступ к закрытым копейкам) | `ToString()` (друзей в C# нет) |
| Вывод иерархии | `operator<<(ostream&, const BaseDrone&)` → виртуальный `Describe()` | `ToString()` → виртуальный `Describe()` |
| Обобщённая функция | `BatteryPercent<T>` с концептом `Numeric` | `BatteryPercent<T> where T : INumber<T>` |
| Обобщённый класс | `DroneFleet<T> requires std::derived_from<T, BaseDrone>` | `DroneFleet<T> where T : BaseDrone` |
| Обобщённый метод внутри | `TakeAll<U> requires std::derived_from<U, T>` | `TakeAll<U> where U : T` |

---

## Структура проекта

```
drone-control-system/
├── base_drone.hpp / base_drone.cpp         — абстрактный класс BaseDrone (+ friend operator<<)
├── scout_drone.hpp / scout_drone.cpp       — наследник ScoutDrone
├── strike_drone.hpp / strike_drone.cpp     — наследник StrikeDrone
├── target.hpp / target.cpp                 — класс Target (цель)
├── mission.hpp / mission.cpp               — класс Mission (+ перегрузка FindDrone)
├── i_repairable.hpp                        — интерфейс IRepairable (ЛР 5)
├── i_attack_strategy.hpp                   — интерфейс IAttackStrategy (ЛР 5)
├── standard_attack_strategy.hpp / .cpp     — стратегия атаки (ЛР 5)
├── precision_attack_strategy.hpp / .cpp    — стратегия атаки (ЛР 5)
├── exceptions.hpp                          — классы исключений (ЛР 5)
├── credits.hpp                             — НОВОЕ: класс Credits (деньги, операторы)
├── fleet.hpp                               — НОВОЕ: шаблонный DroneFleet<T>, FindDrone,
│                                             BatteryPercent + концепт Numeric
├── main.cpp                                — демонстрационная программа (C++)
├── csharp/                                 — Часть 2: проект на C#
│   ├── BaseDrone.cs                        — + перегрузка FindDrone, ToString()
│   ├── ScoutDrone.cs / StrikeDrone.cs      — наследники (ЛР 4–5)
│   ├── Target.cs / Mission.cs              — цель и миссия (ЛР 4–5)
│   ├── IRepairable.cs / IAttackStrategy.cs — интерфейсы (ЛР 5)
│   ├── StandardAttackStrategy.cs           — стратегии (ЛР 5)
│   ├── PrecisionAttackStrategy.cs
│   ├── Exceptions.cs                       — исключения (ЛР 5)
│   ├── Rubles.cs                           — НОВОЕ: struct с перегрузкой операторов
│   ├── DroneFleet.cs                       — НОВОЕ: обобщённый класс + MathUtils
│   ├── Program.cs                          — точка входа
│   └── csharp.csproj
├── .gitignore
└── README.md
```

Шаблоны функций и классов целиком находятся в заголовочных файлах
(`fleet.hpp`, `credits.hpp`) — требование к шаблонам C++.

---

## Сборка и запуск

### Часть 1: C++ (стандарт C++20)

**Сборка:**
```bash
g++ -std=c++20 -Wall -Wextra -o lab06 \
    main.cpp \
    base_drone.cpp \
    scout_drone.cpp \
    strike_drone.cpp \
    mission.cpp \
    target.cpp \
    standard_attack_strategy.cpp \
    precision_attack_strategy.cpp
```

**Запуск:**
```bash
./lab06
```

**Требования:** g++ с поддержкой C++20 (концепты, `operator<=>`), Linux.

### Часть 2: C#

**Сборка:**
```bash
cd csharp
dotnet build
```

**Запуск:**
```bash
dotnet run
```

**Требования:** .NET SDK 8.0+ (для `INumber<T>` нужен .NET 7 и новее).

---

## Что демонстрирует программа

### Часть 1: C++

1. **Перегрузка функций** — `FindDrone(fleet, "Falcon-01")` выбирает версию
   со `std::string_view`, `FindDrone(fleet, 3)` — версию с `IdType`.
   Выбор делает компилятор по типам аргументов.
2. **Перегрузка операторов** — `Credits`: составные `+=`/`-=` — методы,
   бинарные `+`/`-`/`*` — свободные функции (работает и `price * 2`, и `2 * price`),
   `operator<=> = default` даёт все шесть сравнений. `explicit` у конструктора
   запрещает неявное превращение числа в сумму.
3. **Дружественные функции** — `operator<<` для `Credits` объявлен `friend`,
   так как нужен доступ к закрытому полю `m_kopecks`. Для иерархии
   `operator<<(ostream&, const BaseDrone&)` вызывает виртуальный `Describe()`:
   статический выбор оператора, внутри — позднее связывание.
4. **Шаблонная функция** — `BatteryPercent<T>` с концептом
   `Numeric = std::integral<T> || std::floating_point<T>`.
   Вызовы `BatteryPercent(75, 100)` и `BatteryPercent(1.5, 6.0)` создают две версии.
   Недопустимые вызовы (разные типы, строки, `Credits`) закомментированы в `main.cpp`.
5. **Шаблонный класс** — `DroneFleet<T> requires std::derived_from<T, BaseDrone>`
   используется с двумя типами: `DroneFleet<ScoutDrone>` и `DroneFleet<BaseDrone>`.
   Обычные методы: `Add`, `Size`, `CountAvailable`, `operator[]`.
   Шаблонный метод: `TakeAll<U> requires std::derived_from<U, T>` —
   общий флот забирает разведчиков (`U = ScoutDrone`, `T = BaseDrone`).

### Часть 2: C#

1. **Перегрузка методов** — статические `BaseDrone.FindDrone(fleet, string)` и
   `FindDrone(fleet, int)`.
2. **Перегрузка операторов** — `readonly struct Rubles`: `+`, `-`, `*`,
   `==`/`!=` и `<`/`>` перегружены парами поверх `Equals`/`GetHashCode`,
   реализованы `IEquatable<Rubles>` и `IComparable<Rubles>`.
3. **Вместо друзей** — `ToString()`: в C# нет `friend`, ближайший аналог
   доступа «для своих» — `internal` (вся сборка).
4. **Обобщённый метод** — `MathUtils.BatteryPercent<T> where T : INumber<T>`:
   обобщённая арифметика .NET 7+, работает с `int` и `double`.
5. **Обобщённый класс** — `DroneFleet<T> where T : BaseDrone` с индексатором
   `this[int]` (аналог `operator[]`), обобщённый метод `TakeAll<U> where U : T`.
