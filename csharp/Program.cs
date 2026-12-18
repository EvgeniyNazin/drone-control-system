using System;
using System.Collections.Generic;
using Tactical;

Console.OutputEncoding = System.Text.Encoding.UTF8;
Console.WriteLine("=== Лабораторная работа 5 (C#): Полиморфизм ===\n");

// 1. Создание объектов
var scout1 = new ScoutDrone(1, "Raven-01", 100);
var strike1 = new StrikeDrone(2, "Falcon-01", 100, 5);
var strike2 = new StrikeDrone(3, "Falcon-02", 50, 0);

Console.WriteLine($"\nСоздано дронов: {BaseDrone.CreatedCount}\n");

// 2. Раннее и позднее связывание
Console.WriteLine("--- Раннее и позднее связывание ---");
var fleet = new List<BaseDrone> { scout1, strike1, strike2 };

foreach (var drone in fleet)
{
    // Раннее связывание: GetKind() — невиртуальный, вызывается версия BaseDrone
    Console.WriteLine($"GetKind(): {drone.GetKind()}");
    // Позднее связывание: Describe() — виртуальный, вызывается версия наследника
    Console.WriteLine($"Describe(): {drone.Describe()}\n");
}

// 3. Проверка типа через is/as
Console.WriteLine("--- Проверка типа (is/as) ---");
foreach (var drone in fleet)
{
    if (drone is IRepairable repairable)
    {
        Console.WriteLine($"{drone.Name} реализует IRepairable: {repairable.GetRepairStatus()}");
    }
    else
    {
        Console.WriteLine($"{drone.Name} не реализует IRepairable");
    }
}
Console.WriteLine();

// 4. Конфигурирование (динамическое)
Console.WriteLine("--- Конфигурирование объекта поведения ---");
Console.WriteLine($"Исходная стратегия Falcon-01: {strike1.GetAttackStrategyName()}");
strike1.SetAttackStrategy(new PrecisionAttackStrategy());
Console.WriteLine($"Новая стратегия Falcon-01: {strike1.GetAttackStrategyName()}\n");

// 5. Работа миссии с исключениями
Console.WriteLine("--- Работа Миссии (с исключениями) ---");
{
    var missionAlpha = new Mission(100, "Operation Alpha");
    
    missionAlpha.AddTarget(1, "Enemy Radar");
    missionAlpha.AddTarget(2, "Ammo Depot");

    missionAlpha.AssignDrone(scout1);
    missionAlpha.AssignDrone(strike1);
    missionAlpha.AssignDrone(strike2);

    missionAlpha.ExecuteStrike(0, 0);  // Scout обнаруживает
    missionAlpha.ExecuteStrike(1, 1);  // Strike атакует (новая стратегия)
    missionAlpha.ExecuteStrike(1, 2);  // Strike без БК — исключение
    missionAlpha.ExecuteStrike(1, 1);  // Повторная атака уничтоженной цели — исключение
}

// 6. Ремонт через интерфейс
Console.WriteLine("\n--- Ремонт через интерфейс IRepairable ---");
foreach (var drone in fleet)
{
    if (drone is IRepairable repairable)
    {
        if (repairable.NeedsRepair())
        {
            Console.WriteLine($"{drone.Name} нуждается в ремонте.");
            repairable.Repair();
        }
    }
}

// 7. Сортировка через IComparable
Console.WriteLine("\n--- Сортировка через IComparable ---");
fleet.Sort();
Console.WriteLine("После сортировки по имени:");
foreach (var drone in fleet)
{
    Console.WriteLine($"  {drone.Name}");
}

Console.WriteLine("\n=== Конец программы ===");
