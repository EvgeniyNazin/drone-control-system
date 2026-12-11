# Лабораторная работа №5

**Тема:** Полиморфизм. Интерфейсы. Конфигурирование. Исключения.  
**Студент:** Назин Е.П., группа ПИ-53  
**Преподаватель:** Рахманин Д.С.  
**Дисциплина:** Объектно-ориентированное программирование  
**Семестр:** 3

---

## Описание

Работа продолжает ЛР 4. В проект добавляются интерфейсы, множественное наследование, раннее и позднее связывание, конфигурирование объектов через объекты поведения и обработка исключений для проверок правил предметной области.

Работа состоит из двух частей:

- **Часть 1 (C++)** — интерфейсы как абстрактные классы, `dynamic_cast`, `std::unique_ptr<IAttackStrategy>` для конфигурирования, собственные классы исключений, `noexcept` для деструкторов и перемещающих операций.
- **Часть 2 (C#)** — интерфейсы `interface`, `is`/`as` для проверки типа, `IComparable<BaseDrone>` для сортировки, блок `finally`, собственные классы исключений.

---

## Иерархия классов

```
BaseDrone (абстрактный)
├── IRepairable (интерфейс)
│   └── реализуется: ScoutDrone, StrikeDrone
├── ScoutDrone (sealed/final)
│   └── множественное наследование: BaseDrone + IRepairable
└── StrikeDrone (sealed/final)
    ├── множественное наследование: BaseDrone + IRepairable
    └── агрегация: IAttackStrategy (объект поведения)
        ├── StandardAttackStrategy (конкретная стратегия)
        └── PrecisionAttackStrategy (конкретная стратегия)
```

### Контракты интерфейсов

- **`IRepairable`** — «объект можно отремонтировать»: методы `Repair()`, `NeedsRepair()`, `GetRepairStatus()`. Код, работающий через `IRepairable`, не знает конкретных классов дронов.
- **`IAttackStrategy`** — «объект знает, как атаковать»: методы `Execute()`, `GetName()`. Поведение дрона меняется при замене стратегии.

---

## Структура проекта

```
drone-control-system/
├── base_drone.hpp / base_drone.cpp         — абстрактный класс BaseDrone
├── scout_drone.hpp / scout_drone.cpp       — наследник ScoutDrone
├── strike_drone.hpp / strike_drone.cpp     — наследник StrikeDrone
├── target.hpp / target.cpp                 — класс Target (цель)
├── mission.hpp / mission.cpp               — класс Mission (миссия)
├── i_repairable.hpp                        — интерфейс IRepairable
├── i_attack_strategy.hpp                   — интерфейс IAttackStrategy
├── standard_attack_strategy.hpp / .cpp     — стратегия StandardAttackStrategy
├── precision_attack_strategy.hpp / .cpp    — стратегия PrecisionAttackStrategy
├── exceptions.hpp                          — классы исключений
├── main.cpp                                — демонстрационная программа (C++)
├── csharp/                                 — Часть 2: проект на C#
│   ├── BaseDrone.cs                        — абстрактный класс (IComparable)
│   ├── ScoutDrone.cs                       — наследник + IRepairable
│   ├── StrikeDrone.cs                      — наследник + IRepairable
│   ├── Target.cs                           — класс Target
│   ├── Mission.cs                          — класс Mission (с finally)
│   ├── IRepairable.cs                      — интерфейс
│   ├── IAttackStrategy.cs                  — интерфейс
│   ├── StandardAttackStrategy.cs           — конкретная стратегия
│   ├── PrecisionAttackStrategy.cs          — конкретная стратегия
│   ├── Exceptions.cs                       — классы исключений
│   ├── Program.cs                          — точка входа
│   └── csharp.csproj                       — файл проекта .NET
├── .gitignore
└── README.md
```

---

## Сборка и запуск

### Часть 1: C++

**Сборка:**

```bash
g++ -std=c++20 -Wall -Wextra -o lab05 \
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
./lab05
```

**Требования:**

- Компилятор: `g++` с поддержкой стандарта C++20
- ОС: Linux (тестировалось на ArchLinux)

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

**Требования:**

- .NET SDK 8.0 (или новее)

---

## Что демонстрирует программа

### Часть 1: C++

- **Интерфейс `IRepairable`**  
  Абстрактный класс только из чисто виртуальных методов и виртуального деструктора. Реализуют `ScoutDrone` и `StrikeDrone`. Функция ремонта р>

- **Множественное наследование**  
  `class StrikeDrone final : public BaseDrone, public IRepairable` — один базовый класс с состоянием плюс интерфейс без полей. Ромбовидного н>

- **Раннее и позднее связывание**  
  Невиртуальный `GetKind()` вызывается по типу указателя `BaseDrone*` (раннее связывание — версия `BaseDrone::GetKind()`). Виртуальный `Descr>

- **Проверка типа через `dynamic_cast`**  
  `dynamic_cast<IRepairable*>(drone.get())` возвращает `nullptr`, если дрон не реализует интерфейс. Длинная цепочка таких проверок — признак >

- **Конфигурирование объекта поведения**  
  `StrikeDrone` хранит `std::unique_ptr<IAttackStrategy>`. Метод `SetAttackStrategy()` позволяет динамически заменить стратегию атаки — повед>

- **Исключения**  
  - `NoAmmoException`, `LowBatteryException`, `TargetAlreadyDestroyedException` — наследники `std::runtime_error`.
  - `throw` создаёт исключение при нарушении правила.
  - `catch` перехватывает от частного к общему, по `const&`.
  - Деструкторы и перемещающие операции помечены `noexcept`.

- **Статические члены**  
  Счётчик `BaseDrone::GetCreatedCount()` показывает, сколько дронов было создано.

### Часть 2: C#

- **Интерфейсы**  
  Ключевое слово `interface`. Имя по маске `I*`. Класс реализует несколько интерфейсов: `class StrikeDrone : BaseDrone, IRepairable`.

- **Раннее и позднее связывание**  
  В C# метод виртуален только если объявлен `virtual`. Метод наследника с тем же именем без `override` скрывает метод базы — это помечается с>

- **Проверка типа**  
  `is` и `as` вместо `dynamic_cast`: `if (drone is IRepairable repairable)`.

- **Стандартный интерфейс `IComparable<BaseDrone>`**  
  Реализация `CompareTo()` позволяет сортировать дронов по имени через `fleet.Sort()`.

- **Сравнение по содержимому**  
  Переопределены `Equals()` и `GetHashCode()` — два дрона равны, если совпадают `Id` и `Name`.

- **Блок `finally`**  
  В `Mission.ExecuteStrike()` блок `finally` выполняется при любом исходе — и после успешного удара, и после исключения. Освобождение ресурса>

- **Исключения**  
  Собственные классы наследуют от `Exception`. Перехват от частного к общему. Пустых `catch` и `catch (Exception e)` «на всякий случай» нет.

- **Директива `using`**  
  `using System.Collections.Generic;` для работы с `List<T>`.
