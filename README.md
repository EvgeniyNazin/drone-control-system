# Лабораторная работа №7
## Тема: Контейнеры, алгоритмы и лямбда-функции

**Студент:** Назин Е.П., группа ПИ-53  
**Преподаватель:** Рахманин Д.С.  
**Дисциплина:** Объектно-ориентированное программирование  
**Семестр:** 3

---

## Описание

Работа продолжает ЛР 6. Хранение объектов проекта переведено на стандартные контейнеры,
ручные циклы заменены стандартными алгоритмами, а поведение в алгоритмы передаётся
лямбда-функциями.

- **Часть 1 (C++)** — STL: `std::array`, `std::vector`, `std::list`, `std::map`, `std::span`;
  алгоритмы и представления (`std::ranges`, `std::views`); `std::variant` + `std::visit`;
  захват по значению и по ссылке, `[this]`; `std::function` в поле; обобщённая лямбда.
- **Часть 2 (C#)** — коллекции .NET и LINQ: массив, `List<T>`, `LinkedList<T>`,
  `SortedDictionary<TKey,TValue>`, `ReadOnlySpan<T>`; `abstract record` + наследники + `switch`;
  захват переменной; `Func<T,TResult>` в свойстве; обобщённый метод вместо обобщённой лямбды.

---

## Таблица контейнеров

| Контейнер (C++) | Аналог (C#) | Что хранится | Почему выбран |
|---|---|---|---|
| `std::array<Credits, 3>` | `Rubles[]` | Тарифы ремонта по категориям обслуживания | Размер фиксирован (всегда 3), доступ по номеру O(1) |
| `std::vector<std::unique_ptr<BaseDrone>>` | `List<BaseDrone>` | Ангар: разведчики и ударные дроны | Объекты базового и производного классов; быстрые доступ по номеру и добавление в конец |
| `std::vector<Sortie>` | `List<Sortie>` | Журнал вылетов | Сортировка, поиск, копирование и удаление по условию |
| `std::list<std::string>` | `LinkedList<string>` | Очередь на ремонт | Вставка/удаление в середине без сдвига; ссылки на элементы не «съезжают» |
| `std::map<std::string, Credits>` | `SortedDictionary<string, Rubles>` | Долги за ремонт по имени дрона | Поиск по ключу и обход по алфавиту (упорядоченное дерево) |
| `std::span<const Credits>` | `ReadOnlySpan<Rubles>` | «Окно» на тарифы/стоимости | `Total` принимает и массив, и вектор, и их часть — без копии |

В C++ объекты иерархии хранятся через `std::unique_ptr<BaseDrone>` (владение, без срезки);
в C# коллекции хранят ссылки, поэтому `List<BaseDrone>` принимает наследников напрямую.

---

## Структура проекта

```
drone-control-system/
├── base_drone.hpp / base_drone.cpp         — абстрактный класс BaseDrone (+ friend operator<<)
├── scout_drone.hpp / scout_drone.cpp       — наследник ScoutDrone
├── strike_drone.hpp / strike_drone.cpp     — наследник StrikeDrone
├── target.hpp / target.cpp                 — класс Target
├── mission.hpp / mission.cpp               — Mission (FindDrone через ranges::find_if)
├── i_repairable.hpp / i_attack_strategy.hpp— интерфейсы (ЛР 5)
├── standard_attack_strategy.hpp / .cpp     — стратегии атаки (ЛР 5)
├── precision_attack_strategy.hpp / .cpp
├── exceptions.hpp                          — исключения (ЛР 5)
├── credits.hpp                             — класс Credits (деньги, операторы)
├── fleet.hpp                               — шаблонный DroneFleet<T>, FindDrone, BatteryPercent
├── sortie.hpp                              — НОВОЕ: Sortie, ServiceCategory, array тарифов, Total(span)
├── payment.hpp                             — НОВОЕ: Cash/Card/Waiver, variant, Overloaded
├── repair_calculator.hpp                   — НОВОЕ: std::function<Credits(int)> в поле
├── sortie_registry.hpp                     — НОВОЕ: захват [this] + count_if
├── main.cpp                                — демонстрационная программа (C++)
├── csharp/                                 — Часть 2: проект на C#
│   ├── BaseDrone.cs / ScoutDrone.cs / StrikeDrone.cs
│   ├── Target.cs / Mission.cs
│   ├── IRepairable.cs / IAttackStrategy.cs
│   ├── StandardAttackStrategy.cs / PrecisionAttackStrategy.cs
│   ├── Exceptions.cs / Rubles.cs / DroneFleet.cs
│   ├── Sortie.cs                           — НОВОЕ: record вылета
│   ├── Payment.cs                          — НОВОЕ: abstract record + switch
│   ├── RepairCalculator.cs                 — НОВОЕ: Func<int, Rubles> в свойстве
│   ├── SortieRegistry.cs                   — НОВОЕ: захват this + Count
│   ├── RepairRates.cs                      — НОВОЕ: массив тарифов, Total(ReadOnlySpan)
│   ├── Program.cs                          — точка входа
│   └── csharp.csproj
├── .gitignore
└── README.md
```

Шаблоны функций и классов целиком находятся в заголовочных файлах (`fleet.hpp`).

---

## Сборка и запуск

### Часть 1: C++ (стандарт C++20)

**Сборка:**
```bash
g++ -std=c++20 -Wall -Wextra -o lab07 \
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
./lab07
```

**Требования:** g++ с поддержкой C++20 (ranges, views, variant), Linux.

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

**Требования:** .NET SDK 8.0+ (`MinBy`/`MaxBy`, `ReadOnlySpan<T>`).

---

## Что демонстрирует программа

### Часть 1: C++

1. **Контейнеры** — `array` (тарифы), `vector` (ангар с базой+наследниками, журнал вылетов),
   `list` (очередь на ремонт), `map` (долги по алфавиту), `span` (`Total` для массива/вектора/части).
2. **Алгоритмы** — `ranges::sort` (по повреждениям), `find_if` (первый повреждённый),
   `find` + `erase` (выход из очереди), `min_element`/`max_element` (проекция на поле),
   `copy_if` (подборка), `copy` (архив), `erase_if` (убрать завершённые),
   `transform` (стоимости ремонта), `any_of` (есть ли срочные),
   `views::filter | views::transform` (имена должников, лениво).
3. **`std::variant` + `std::visit`** — оплата ремонта: `Cash`, `Card`, `Waiver`;
   обработка через `Overloaded`; сумма оплаченного — обобщённой лямбдой с `if constexpr (requires ...)`.
4. **Лямбды в алгоритмах** — условия поиска/фильтрации/удаления, правило сортировки, преобразования.
5. **Захват** — `[limit]` (копия) против `[&limit]` (ссылка): переменная меняется после создания
   лямбды, по выводу видна разница; `[this]` в `SortieRegistry::CountDamaged()`.
6. **`std::function` в поле** — `RepairCalculator`: правило расчёта задаётся лямбдой и заменяется
   другой лямбдой (сравнение с объектом поведения `IAttackStrategy` из ЛР 5).
7. **Обобщённая лямбда** — `printAll` с параметром `auto`: вызывается с `vector<Credits>` и `list<string>`.

### Часть 2: C#

1. **Коллекции** — `Rubles[]`, `List<BaseDrone>`, `List<Sortie>`, `LinkedList<string>`,
   `SortedDictionary<string, Rubles>`, `ReadOnlySpan<Rubles>` (`Total`).
2. **LINQ** — `Sort`, `Find`, `MinBy`/`MaxBy`, `Where().ToList()`, `ToList()`, `RemoveAll`,
   `Select`, `Any`, ленивые `Where | Select`, `Find` + `Remove` у `LinkedList`.
3. **`abstract record` + `switch`** — `Payment` (`Cash`/`Card`/`Waiver`); в C# нет проверки
   полноты как у `std::visit`, поэтому ветка `_`.
4. **Захват** — C# захватывает саму переменную: лямбда видит изменение `limit` (аналог `[&]`,
   но без риска повиснуть).
5. **`Func<int, Rubles>` в свойстве** — `RepairCalculator.Policy` заменяется другой лямбдой.
6. **Обобщённый метод вместо обобщённой лямбды** — `PrintAll<T>(IEnumerable<T>)`.
7. **Захват `this`** — `SortieRegistry.CountDamaged()` обращается к полю `_graceDamage`.


