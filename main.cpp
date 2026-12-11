#include "mission.hpp"
#include "scout_drone.hpp"
#include "strike_drone.hpp"
#include "precision_attack_strategy.hpp"
#include "i_repairable.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <memory>
#include <vector>

int main()
{
    std::cout << "=== Лабораторная работа 5: Полиморфизм ===\n\n";

    // 1. Создание объектов
    auto scout1 = std::make_shared<tactical::ScoutDrone>(1, "Raven-01", 100);
    auto strike1 = std::make_shared<tactical::StrikeDrone>(2, "Falcon-01", 100, 5);
    auto strike2 = std::make_shared<tactical::StrikeDrone>(3, "Falcon-02", 50, 0);

    std::cout << "\nСоздано дронов: " << tactical::BaseDrone::GetCreatedCount() << "\n\n";

    // 2. Раннее и позднее связывание
    std::cout << "--- Раннее и позднее связывание ---\n";
    std::vector<std::shared_ptr<tactical::BaseDrone>> fleet = { scout1, strike1, strike2 };
    
    for (const auto& drone : fleet)
    {
        // Раннее связывание: GetKind() — невиртуальный, вызывается версия BaseDrone
        std::cout << "GetKind(): " << drone->GetKind() << "\n";
        // Позднее связывание: Describe() — виртуальный, вызывается версия наследника
        std::cout << "Describe(): " << drone->Describe() << "\n\n";
    }

    // 3. Проверка типа через dynamic_cast
    std::cout << "--- Проверка типа (dynamic_cast) ---\n";
    for (const auto& drone : fleet)
    {
        if (auto* repairable = dynamic_cast<tactical::IRepairable*>(drone.get()))
        {
            std::cout << drone->GetName() << " реализует IRepairable: " 
                      << repairable->GetRepairStatus() << "\n";
        }
        else
        {
            std::cout << drone->GetName() << " не реализует IRepairable\n";
        }
    }
    std::cout << "\n";

    // 4. Конфигурирование (динамическое)
    std::cout << "--- Конфигурирование объекта поведения ---\n";
    std::cout << "Исходная стратегия Falcon-01: " << strike1->GetAttackStrategyName() << "\n";
    strike1->SetAttackStrategy(std::make_unique<tactical::PrecisionAttackStrategy>());
    std::cout << "Новая стратегия Falcon-01: " << strike1->GetAttackStrategyName() << "\n\n";

    // 5. Работа миссии с исключениями
    std::cout << "--- Работа Миссии (с исключениями) ---\n";
    {
        auto missionAlpha = std::make_unique<tactical::Mission>(100, "Operation Alpha");
        
        missionAlpha->AddTarget(1, "Enemy Radar");
        missionAlpha->AddTarget(2, "Ammo Depot");

        missionAlpha->AssignDrone(scout1);
        missionAlpha->AssignDrone(strike1);
        missionAlpha->AssignDrone(strike2);

        // Успешное выполнение
        missionAlpha->ExecuteStrike(0, 0);  // Scout обнаруживает
        missionAlpha->ExecuteStrike(1, 1);  // Strike атакует (новая стратегия)
        
        // Исключение: нет боекомплекта
        missionAlpha->ExecuteStrike(1, 2);  // Strike без БК
        
        // Исключение: цель уже уничтожена
        missionAlpha->ExecuteStrike(1, 1);  // Повторная атака уничтоженной цели
        
        std::cout << "\n[Инфо] Выход из блока. Миссия уничтожается.\n";
    }

    // 6. Ремонт через интерфейс
    std::cout << "\n--- Ремонт через интерфейс IRepairable ---\n";
    for (auto& drone : fleet)
    {
        if (auto* repairable = dynamic_cast<tactical::IRepairable*>(drone.get()))
        {
            if (repairable->NeedsRepair())
            {
                std::cout << drone->GetName() << " нуждается в ремонте.\n";
                repairable->Repair();
            }
        }
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
