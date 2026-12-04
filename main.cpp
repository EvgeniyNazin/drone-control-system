//
// ФАЙЛ main.cpp
//
#include "drone.hpp"
#include "mission.hpp"
#include <iostream>
#include <memory>

int main()
{
    std::cout << "=== Начало программы ===\n\n";

    // shared_ptr: Drone создаётся через shared_ptr, чтобы Mission могла
    // хранить weak_ptr и проверять, жив ли дрон (агрегация)
    auto scoutDrone  = std::make_shared<tactical::Drone>(1, "Разведчик-01", 0, 100);
    auto strikeDrone = std::make_shared<tactical::Drone>(2, "Ударный-01", 2, 100);

    std::cout << "\n--- Блок 1: Демонстрация композиции и агрегации ---\n";
    {
        auto missionAlpha = std::make_unique<tactical::Mission>(100, "Удар Альфа");

        missionAlpha->AddTarget(1, "Вражеский радар");
        missionAlpha->AddTarget(2, "Склад боеприпасов");
        missionAlpha->AssignDrone(scoutDrone);
        missionAlpha->AssignDrone(strikeDrone);

        std::cout << "use_count(strikeDrone) = " << strikeDrone.use_count() << "\n";

        missionAlpha->ExecuteStrike(0, 1); // атака радара
        missionAlpha->ExecuteStrike(1, 0); // нарушение правила разведчика - без боекомплектп

        std::cout << "\n[Инфо] Выход из блока. Миссия (unique_ptr) будет уничтожена.\n";
    }
    // missionAlpha уничтожена, ведь выход за зону видимости произошёл

    std::cout << "\n--- Блок 2: Демонстрация unique_ptr для массивов ---\n";
    std::cout << "Создание динамического массива дронов...\n";
    // Массив умных указателей на Drone
    auto droneArray = std::make_unique<std::shared_ptr<tactical::Drone>[]>(2);
    droneArray[0] = std::make_shared<tactical::Drone>(3, "Динамический-1", 5, 50);
    droneArray[1] = std::make_shared<tactical::Drone>(4, "Динамический-2", 5, 50);

    std::cout << "Создание массива указателей на миссии...\n";
    // Массив умных указателей на Mission
    auto missionPtrs = std::make_unique<std::unique_ptr<tactical::Mission>[]>(2);
    missionPtrs[0] = std::make_unique<tactical::Mission>(200, "Динамическая миссия 1");
    missionPtrs[1] = std::make_unique<tactical::Mission>(201, "Динамическая миссия 2");

    missionPtrs[0]->AddTarget(10, "Мост");
    missionPtrs[0]->AssignDrone(droneArray[0]);
    missionPtrs[0]->ExecuteStrike(0, 0);

    std::cout << "\n[Инфо] Очистка динамической памяти (автоматически через unique_ptr)...\n";

    std::cout << "\n--- Блок 3: Демонстрация weak_ptr ---\n";
    {
        auto tempMission = std::make_unique<tactical::Mission>(300, "Временная миссия");
        auto tempDrone   = std::make_shared<tactical::Drone>(5, "Временный дрон", 3, 100);

        tempMission->AssignDrone(tempDrone);
        std::cout << "use_count(tempDrone) = " << tempDrone.use_count() << "\n";

        tempMission->AddTarget(20, "Временная цель");
        tempMission->ExecuteStrike(0, 0);

        std::cout << "\n[Инфо] Уничтожаем дрона (reset)...\n";
        tempDrone.reset();
        std::cout << "use_count(tempDrone) = " << tempDrone.use_count() << "\n";

        tempMission->ExecuteStrike(0, 0);
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}