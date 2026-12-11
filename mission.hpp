#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace tactical
{
class Target;
class BaseDrone;

class Mission
{
public:
    using IdType = std::int32_t;

private:
    static constexpr auto TAG       = "mission";
    static constexpr auto BASE_NAME = "noname";

protected:
    IdType                        m_id{};
    std::string                   m_name{ BASE_NAME };
    std::vector<std::unique_ptr<Target>> m_targets{};
    std::vector<std::shared_ptr<BaseDrone>> m_drones{};

public:
    Mission(IdType id, std::string_view name);
    Mission(const Mission&) = delete;
    Mission(Mission&&) noexcept = default;
    Mission& operator=(const Mission&) = delete;
    Mission& operator=(Mission&&) noexcept = default;
    ~Mission();

    [[nodiscard]] auto GetId() const -> IdType { return m_id; }
    [[nodiscard]] auto GetName() const -> std::string_view { return m_name; }

    void AddTarget(IdType targetId, std::string_view targetName);
    void AssignDrone(const std::shared_ptr<BaseDrone>& drone);
    void ExecuteStrike(std::size_t targetIdx, std::size_t droneIdx);
};
}
