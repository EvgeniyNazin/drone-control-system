#include "scout_drone.hpp"
#include "target.hpp"
#include "exceptions.hpp"
#include <iostream>

namespace tactical
{
ScoutDrone::ScoutDrone(IdType id, std::string_view name, std::int32_t battery)
    : BaseDrone{ id, name, battery }
{
    std::cout << "[" << TYPE_TAG << "] Инициализация разведчика.\n";
}

ScoutDrone::ScoutDrone(const ScoutDrone& other)
    : BaseDrone{ other.GetId(), other.GetName(), other.GetBattery() }
{
    std::cout << "[" << TYPE_TAG << "] Копирование разведчика.\n";
}


void ScoutDrone::Repair()
{
    if (m_battery >= 100)
    {
        std::cout << "[" << TYPE_TAG << "] Дрон \"" << m_name 
                  << "\" не нуждается в ремонте.\n";
        return;
    }
    m_battery = 100;
    std::cout << "[" << TYPE_TAG << "] Дрон \"" << m_name 
              << "\" отремонтирован. Батарея: " << m_battery << "\n";
}

bool ScoutDrone::NeedsRepair() const
{
    return m_battery < MIN_BATTERY_FOR_REPAIR;
}

std::string ScoutDrone::GetRepairStatus() const
{
    return m_name + ": батарея " + std::to_string(m_battery) + "/100" + 
           (NeedsRepair() ? " [ТРЕБУЕТ РЕМОНТА]" : "");
}

bool ScoutDrone::ExecuteTask(Target& target)
{
    if (m_battery <= 0)
    {
        throw LowBatteryException{m_name};
    }
    
    --m_battery;
    std::cout << "[" << TYPE_TAG << "] Действие: разведчик \"" << m_name 
              << "\" обнаружил цель \"" << target.GetName() << "\".\n";
    return true;
}

std::string ScoutDrone::Describe() const
{
    return BaseDrone::Describe() + ", Тип: Разведчик";
}

std::unique_ptr<BaseDrone> ScoutDrone::Clone() const
{
    return std::make_unique<ScoutDrone>(*this);
}
}
