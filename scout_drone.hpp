//
// ФАЙЛ scout_drone.hpp
//
#pragma once
#include "base_drone.hpp"

namespace tactical
{
class ScoutDrone final : public BaseDrone
{
private:
    static constexpr auto TYPE_TAG = "scout";

public:
    ScoutDrone(IdType id, std::string_view name, std::int32_t battery);

    bool ExecuteTask(Target& target) override;
    std::string Describe() const override;
};
} // namespace tactical
