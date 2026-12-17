using System;
using System.Collections.Generic;
using Tactical;

Console.OutputEncoding = System.Text.Encoding.UTF8;
Console.WriteLine("=== Лабораторная работа 6 (C#): Статический полиморфизм ===\n");

// 1. Перегрузка функций Find
Console.WriteLine("--- Перегрузка функций ---");
var scout1 = new ScoutDrone(1, "Raven-01", 100);
var strike1 = new StrikeDrone(2, "Falcon-01", 100, 5);
var strike2 = new StrikeDrone(3, "Falcon-02", 50, 0);

var fleet = new List<BaseDrone> { scout1, strike1, strike2 };

var foundByName = BaseDrone.FindDrone(fleet, "Falcon-01");
var foundById = BaseDrone.FindDrone(fleet, 3);

Console.WriteLine($"Найден по имени: {foundByName?.Name ?? "не найден"}");
Console.WriteLine($"Найден по ID: {foundById?.Name ?? "не найден"}\n");

// 2. Класс Rubles и перегрузка операторов
Console.WriteLine("--- Класс Rubles (перегрузка операторов) ---");
var repairCost = new Rubles(150);
var deposit = new Rubles(250, 50);
var total = repairCost * 2 + deposit;

Console.WriteLine($"Стоимость ремонта: {repairCost}");
Console.WriteLine($"Залог: {deposit}");
Console.WriteLine($"Итого (ремонт*2 + залог): {total}");

total += new Rubles(0, 99);
Console.WriteLine($"После += 0.99: {total}");

Console.WriteLine($"repairCost < deposit: {repairCost < deposit}");
Console.WriteLine($"repairCost == new Rubles(150, 0): {repairCost == new Rubles(150, 0)}\n");

// 3. ToString() для иерархии
Console.WriteLine("--- ToString() для иерархии ---");
foreach (var drone in fleet)
{
    Console.WriteLine(drone);  // вызывается виртуальный Describe()
}
Console.WriteLine();

// 4. Обобщённый метод BatteryPercent
Console.WriteLine("--- Обобщённый метод BatteryPercent ---");
Console.WriteLine($"BatteryPercent(75, 100) = {MathUtils.BatteryPercent(75, 100)}%");
Console.WriteLine($"BatteryPercent(1.5, 6.0) = {MathUtils.BatteryPercent(1.5, 6.0)}%\n");

// 5. Обобщённый класс DroneFleet
Console.WriteLine("--- Обобщённый класс DroneFleet ---");
var scouts = new DroneFleet<ScoutDrone>("Разведчики");
scouts.Add(new ScoutDrone(10, "Scout-A", 100));
scouts.Add(new ScoutDrone(11, "Scout-B", 50));

var allDrones = new DroneFleet<BaseDrone>("Все дроны");
allDrones.Add(new StrikeDrone(20, "Strike-X", 100, 10));

Console.WriteLine($"Разведчиков: {scouts.Count}");
Console.WriteLine($"Всего дронов: {allDrones.Count}");

allDrones.TakeAll(scouts);
Console.WriteLine($"После TakeAll — всего дронов: {allDrones.Count}");
Console.WriteLine($"Разведчиков осталось: {scouts.Count}");

Console.WriteLine("\n=== Конец программы ===");