#pragma once
#include "base_drone.hpp"
#include "i_repairable.hpp"

namespace tactical
{
class ScoutDrone final : public BaseDrone, public IRepairable
{
private:
    static constexpr auto TYPE_TAG = "scout";
    static constexpr int MIN_BATTERY_FOR_REPAIR = 20;

public:
    ScoutDrone(IdType id, std::string_view name, std::int32_t battery);
    ScoutDrone(const ScoutDrone& other);
    ScoutDrone(ScoutDrone&& other) noexcept = default;
    ScoutDrone& operator=(ScoutDrone&& other) noexcept = default;
    ~ScoutDrone() override = default;

    // IRepairable
    void Repair() override;
    [[nodiscard]] bool NeedsRepair() const override;
    [[nodiscard]] std::string GetRepairStatus() const override;

    // BaseDrone
    bool ExecuteTask(Target& target) override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseDrone> Clone() const override;

    // Скрытие метода базового класса (раннее связывание)
    [[nodiscard]] std::string GetKind() const { return "Разведчик"; }
};
}
