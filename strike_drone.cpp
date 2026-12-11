#include "strike_drone.hpp"
#include "target.hpp"
#include "standard_attack_strategy.hpp"
#include "exceptions.hpp"
#include <iostream>

namespace tactical
{
StrikeDrone::StrikeDrone(IdType id, std::string_view name, std::int32_t battery, std::int32_t ammo,
                         std::unique_ptr<IAttackStrategy> strategy)
    : BaseDrone{ id, name, battery }
    , m_ammo{ ammo }
    , m_attackStrategy{ strategy ? std::move(strategy) : std::make_unique<StandardAttackStrategy>() }
{
    std::cout << "[" << TYPE_TAG << "] Инициализация ударного дрона (БК: " << m_ammo 
              << ", стратегия: " << m_attackStrategy->GetName() << ").\n";
}

StrikeDrone::StrikeDrone(const StrikeDrone& other)
    : BaseDrone{ other.GetId(), other.GetName(), other.GetBattery() }
    , m_ammo{ other.m_ammo }
    , m_attackStrategy{ std::make_unique<StandardAttackStrategy>() }
{
    std::cout << "[" << TYPE_TAG << "] Копирование ударного дрона.\n";
}

StrikeDrone::StrikeDrone(StrikeDrone&& other) noexcept
    : BaseDrone{ std::move(other) }
    , m_ammo{ other.m_ammo }
    , m_attackStrategy{ std::move(other.m_attackStrategy) }
{
    other.m_ammo = 0;
}



StrikeDrone::~StrikeDrone() = default;

void StrikeDrone::Repair()
{
    m_ammo = MAX_AMMO;
    m_battery = 100;
    std::cout << "[" << TYPE_TAG << "] Дрон \"" << m_name 
              << "\" полностью отремонтирован. БК: " << m_ammo 
              << ", Батарея: " << m_battery << "\n";
}

bool StrikeDrone::NeedsRepair() const
{
    return m_battery < MIN_BATTERY_FOR_REPAIR || m_ammo <= 0;
}

std::string StrikeDrone::GetRepairStatus() const
{
    return m_name + ": батарея " + std::to_string(m_battery) + "/100, БК: " + std::to_string(m_ammo) + 
           (NeedsRepair() ? " [ТРЕБУЕТ РЕМОНТА]" : "");
}

void StrikeDrone::SetAttackStrategy(std::unique_ptr<IAttackStrategy> strategy)
{
    m_attackStrategy = std::move(strategy);
    std::cout << "[" << TYPE_TAG << "] Дрон \"" << m_name 
              << "\" переключён на стратегию: " << m_attackStrategy->GetName() << "\n";
}

std::string StrikeDrone::GetAttackStrategyName() const
{
    return m_attackStrategy ? m_attackStrategy->GetName() : "Не задана";
}

bool StrikeDrone::ExecuteTask(Target& target)
{
    if (m_ammo <= 0)
    {
        throw NoAmmoException{m_name};
    }
    if (m_battery <= 0)
    {
        throw LowBatteryException{m_name};
    }
    if (target.IsDestroyed())
    {
        throw TargetAlreadyDestroyedException{std::string{target.GetName()}};
    }

    --m_ammo;
    --m_battery;
    
    std::cout << "[" << TYPE_TAG << "] " << m_attackStrategy->Execute(m_ammo, m_battery) 
              << " -> цель \"" << target.GetName() << "\"\n";
    target.Destroy();
    return true;
}

std::string StrikeDrone::Describe() const
{
    return BaseDrone::Describe() + ", Тип: Ударный, БК: " + std::to_string(m_ammo) 
           + ", Стратегия: " + GetAttackStrategyName();
}

std::unique_ptr<BaseDrone> StrikeDrone::Clone() const
{
    return std::make_unique<StrikeDrone>(*this);
}
}
