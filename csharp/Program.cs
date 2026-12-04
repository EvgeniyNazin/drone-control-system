using System;
using Tactical;

Console.OutputEncoding = System.Text.Encoding.UTF8;
Console.WriteLine("=== Начало программы ===\n");

// --------------------------------------------------------
// Демонстрация 1: ссылки и копии (класс vs структура)
// --------------------------------------------------------
Console.WriteLine("--- Демонстрация ссылок и копий ---");
var drone1 = new Drone(1, "Разведчик-01", 0, 100);
var drone2 = drone1;          // копируется ССЫЛКА, а не объект
drone2.Recharge();
Console.WriteLine($"drone1: {drone1}");   // БК=10 — изменился!
Console.WriteLine($"drone2: {drone2}");   // БК=10
Console.WriteLine($"ReferenceEquals(drone1, drone2): {ReferenceEquals(drone1, drone2)}\n");

var coords1 = new Coordinates(10, 20);
var coords2 = coords1;        // копируется ЗНАЧЕНИЕ целиком
coords2.X = 100;
Console.WriteLine($"coords1: {coords1}"); // (10, 20) — не изменилась
Console.WriteLine($"coords2: {coords2}\n"); // (100, 20)

// --------------------------------------------------------
// Демонстрация 2: композиция и агрегация
// --------------------------------------------------------
Console.WriteLine("--- Блок 1: Композиция и агрегация ---");
var scoutDrone  = new Drone(1, "Разведчик-01", 0, 100);
var strikeDrone = new Drone(2, "Ударный-01", 2, 100);
{
    var missionAlpha = new Mission(100, "Удар Альфа");
    missionAlpha.AddTarget(1, "Вражеский радар");
    missionAlpha.AddTarget(2, "Склад боеприпасов");
    missionAlpha.AssignDrone(scoutDrone);
    missionAlpha.AssignDrone(strikeDrone);

    missionAlpha.ExecuteStrike(0, 1); // Ударный атакует радар
    missionAlpha.ExecuteStrike(1, 0); // Разведчик без БК — нарушение правила

    Console.WriteLine("\n[Инфо] Выход из блока. В C# объект НЕ уничтожается сразу —" +
                      " его заберёт сборщик мусора.");
}

// --------------------------------------------------------
// Демонстрация 3: освобождение ресурса (IDisposable + using)
// --------------------------------------------------------
Console.WriteLine("\n--- Демонстрация освобождения ресурса (IDisposable) ---");
using (var log = new MissionLog("Боевой журнал"))
{
    log.Write("Миссия начата");
    log.Write("Цель обнаружена");
} // здесь гарантированно вызван Dispose()

// --------------------------------------------------------
// Демонстрация 4: сборщик мусора (WeakReference)
// --------------------------------------------------------
Console.WriteLine("\n--- Демонстрация сборщика мусора ---");
var weakRef = CreateTemporaryDrone();
Console.WriteLine($"Объект жив до GC: {weakRef.IsAlive}");
GC.Collect();
GC.WaitForPendingFinalizers();
Console.WriteLine($"Объект жив после GC: {weakRef.IsAlive}");

Console.WriteLine("\n=== Конец программы ===");

// Объект создаётся в отдельном методе, чтобы локальная переменная
// точно перестала удерживать ссылку после возврата (требование задания)
static WeakReference CreateTemporaryDrone()
{
    var tempDrone = new Drone(99, "Временный дрон", 5, 100);
    var weakRef   = new WeakReference(tempDrone);
    tempDrone = null;             // последняя обычная ссылка исчезла
    return weakRef;
}
