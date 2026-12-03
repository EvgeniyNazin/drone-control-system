//
// ФАЙЛ base_drone.hpp
//
#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <memory>

namespace tactical
{
class Target; // Forward declaration

class BaseDrone
{
public:
    using IdType = std::int32_t;

private:
    static constexpr auto TAG       = "drone";
    static constexpr auto BASE_NAME = "noname";

protected:
    IdType      m_id{};
    std::string m_name{ BASE_NAME };
    std::int32_t m_battery{ 0 };

public:
    BaseDrone(IdType id, std::string_view name, std::int32_t battery);

    BaseDrone()                            = delete;
    BaseDrone(const BaseDrone&)            = delete;
    BaseDrone(BaseDrone&&)                 = delete;
    BaseDrone& operator=(const BaseDrone&) = delete;
    BaseDrone& operator=(BaseDrone&&)      = delete;

    virtual ~BaseDrone();

    [[nodiscard]] auto GetId() const -> IdType
    {
        return m_id;
    }

    [[nodiscard]] auto GetName() const -> std::string_view
    {
        return m_name;
    }

    [[nodiscard]] auto GetBattery() const -> std::int32_t
    {
        return m_battery;
    }

    void Recharge(std::int32_t amount);

    // Чисто виртуальный метод: у каждого дрона своя задача
    virtual bool ExecuteTask(Target& target) = 0;

    // Виртуальный метод описания (для демонстрации override)
    virtual std::string Describe() const;
};
} // namespace tactical
