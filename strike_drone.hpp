#pragma once
#include "base_drone.hpp"
#include "i_repairable.hpp"
#include "i_attack_strategy.hpp"
#include <memory>

namespace tactical
{
class StrikeDrone final : public BaseDrone, public IRepairable
{
private:
    static constexpr auto TYPE_TAG = "strike";
    static constexpr int MAX_AMMO  = 10;
    static constexpr int MIN_BATTERY_FOR_REPAIR = 20;

    std::int32_t m_ammo{ 0 };
    std::unique_ptr<IAttackStrategy> m_attackStrategy;

public:
    StrikeDrone(IdType id, std::string_view name, std::int32_t battery, std::int32_t ammo,
                std::unique_ptr<IAttackStrategy> strategy = nullptr);
    StrikeDrone(const StrikeDrone& other);
    StrikeDrone(StrikeDrone&& other) noexcept;
    StrikeDrone& operator=(StrikeDrone&& other) noexcept;
    ~StrikeDrone() override;

    // IRepairable
    void Repair() override;
    [[nodiscard]] bool NeedsRepair() const override;
    [[nodiscard]] std::string GetRepairStatus() const override;

    // Конфигурирование
    void SetAttackStrategy(std::unique_ptr<IAttackStrategy> strategy);
    [[nodiscard]] std::string GetAttackStrategyName() const;

    // BaseDrone
    bool ExecuteTask(Target& target) override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseDrone> Clone() const override;

    [[nodiscard]] std::int32_t GetAmmo() const { return m_ammo; }
    
    // Скрытие метода базового класса
    [[nodiscard]] std::string GetKind() const { return "Ударный"; }
};
}
