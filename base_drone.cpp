//
// ФАЙЛ base_drone.cpp
//
#include "base_drone.hpp"
#include "target.hpp"
#include <iostream>

namespace tactical
{
BaseDrone::BaseDrone(IdType id, std::string_view name, std::int32_t battery)
    : m_id{ id }
    , m_name{ name }
    , m_battery{ battery }
{
    std::cout << "[" << TAG << "] Создан: " << m_name 
              << " (Батарея: " << m_battery << ")\n";
}

BaseDrone::~BaseDrone()
{
    std::cout << "[" << TAG << "] Уничтожен: " << m_name << "\n";
}

void BaseDrone::Recharge(std::int32_t amount)
{
    m_battery += amount;
    std::cout << "[" << TAG << "] Действие: дрон \"" << m_name 
              << "\" заряжен. Батарея: " << m_battery << "\n";
}

std::string BaseDrone::Describe() const
{
    return m_name + "[ID:" + std::to_string(m_id) + "]";
}
} // namespace tactical
