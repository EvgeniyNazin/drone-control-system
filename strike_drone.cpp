//
// ФАЙЛ strike_drone.cpp
//
#include "strike_drone.hpp"
#include "target.hpp"
#include <iostream>

namespace tactical
{
StrikeDrone::StrikeDrone(IdType id, std::string_view name, std::int32_t battery, std::int32_t ammo)
    : BaseDrone{ id, name, battery }
    , m_ammo{ ammo }
{
    std::cout << "[" << TYPE_TAG << "] Инициализация ударного дрона (БК: " << m_ammo << ").\n";
}

bool StrikeDrone::ExecuteTask(Target& target)
{
    if (m_ammo <= 0)
    {
        std::cout << "[" << TYPE_TAG << "] Нарушение правила: нет боекомплекта! Атака отменена.\n";
        return false;
    }
    if (m_battery <= 0)
    {
        std::cout << "[" << TYPE_TAG << "] Ошибка: батарея разряжена!\n";
        return false;
    }

    // Атака
    --m_ammo;
    --m_battery; 

    std::cout << "[" << TYPE_TAG << "] Действие: дрон \"" << m_name 
              << "\" атакует \"" << target.GetName() 
              << "\". Осталось БК: " << m_ammo << ".\n";
    
    target.Destroy();
    return true;
}

std::string StrikeDrone::Describe() const
{
    // Полная замена или расширение
    return BaseDrone::Describe() + ", Тип: Ударный, БК: " + std::to_string(m_ammo);
}
} // namespace tactical
