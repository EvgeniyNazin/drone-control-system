#include "mission.hpp"
#include "base_drone.hpp"
#include "target.hpp"
#include "exceptions.hpp"
#include <iostream>

namespace tactical
{
Mission::Mission(IdType id, std::string_view name)
    : m_id{ id }
    , m_name{ name.empty() ? BASE_NAME : std::string{name} }
{
    std::cout << "[" << TAG << "] Создана: " << m_name << "\n";
}

Mission::~Mission()
{
    std::cout << "[" << TAG << "] Уничтожена: " << m_name << "\n";
    m_targets.clear();
}

void Mission::AddTarget(IdType targetId, std::string_view targetName)
{
    auto target = std::make_unique<Target>(targetId, targetName);
    m_targets.push_back(std::move(target));
}

void Mission::AssignDrone(const std::shared_ptr<BaseDrone>& drone)
{
    if (!drone)
    {
        std::cout << "[" << TAG << "] Ошибка: передан пустой указатель на дрон.\n";
        return;
    }
    m_drones.push_back(drone);
    std::cout << "[" << TAG << "] Действие: дрон \"" << drone->GetName() 
              << "\" назначен на миссию \"" << m_name << "\".\n";
}

void Mission::ExecuteStrike(std::size_t targetIdx, std::size_t droneIdx)
{
    if (targetIdx >= m_targets.size())
    {
        std::cout << "[" << TAG << "] Ошибка: индекс цели вне диапазона.\n";
        return;
    }
    if (droneIdx >= m_drones.size())
    {
        std::cout << "[" << TAG << "] Ошибка: индекс дрона вне диапазона.\n";
        return;
    }

    std::cout << "--- Выполнение задачи ---\n";
    try
    {
        m_drones[droneIdx]->ExecuteTask(*m_targets[targetIdx]);
    }
    catch (const NoAmmoException& e)
    {
        std::cout << "[" << TAG << "] Исключение: " << e.what() << "\n";
    }
    catch (const LowBatteryException& e)
    {
        std::cout << "[" << TAG << "] Исключение: " << e.what() << "\n";
    }
    catch (const TargetAlreadyDestroyedException& e)
    {
        std::cout << "[" << TAG << "] Исключение: " << e.what() << "\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[" << TAG << "] Неожиданная ошибка: " << e.what() << "\n";
    }
    std::cout << "------------------------\n";
}
}
