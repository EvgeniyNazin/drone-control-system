//
// ФАЙЛ strike_drone.hpp
//
#pragma once
#include "base_drone.hpp"

namespace tactical
{
class StrikeDrone final : public BaseDrone
{
private:
    static constexpr auto TYPE_TAG = "strike";
    static constexpr int MAX_AMMO  = 10;

    std::int32_t m_ammo{ 0 };

public:
    StrikeDrone(IdType id, std::string_view name, std::int32_t battery, std::int32_t ammo);

    bool ExecuteTask(Target& target) override;
    std::string Describe() const override;
};
} // namespace tactical
