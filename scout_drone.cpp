//
// ФАЙЛ scout_drone.cpp
//
#include "scout_drone.hpp"
#include "target.hpp"
#include <iostream>

namespace tactical
{
ScoutDrone::ScoutDrone(IdType id, std::string_view name, std::int32_t battery)
    : BaseDrone{ id, name, battery }
{
    std::cout << "[" << TYPE_TAG << "] Инициализация разведчика.\n";
}

bool ScoutDrone::ExecuteTask(Target& target)
{
    if (m_battery <= 0)
    {
        std::cout << "[" << TYPE_TAG << "] Ошибка: батарея разряжена!\n";
        return false;
    }
    
    // Разведчик просто сканирует цель
    --m_battery; // Расход энергии на полет/скан
    
    std::cout << "[" << TYPE_TAG << "] Действие: разведчик \"" << m_name 
              << "\" обнаружил цель \"" << target.GetName() << "\".\n";
    
    // Разведчик не уничтожает цель, но может её отметить (в рамках ЛР просто вывод)
    return true;
}

std::string ScoutDrone::Describe() const
{
    // Вызов метода базового класса + дополнение
    return BaseDrone::Describe() + ", Тип: Разведчик";
}
} // namespace tactical
