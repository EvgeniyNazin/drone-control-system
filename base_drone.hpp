#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <memory>

namespace tactical
{
class Target;

class BaseDrone
{
public:
    using IdType = std::int32_t;

private:
    static constexpr auto TAG       = "drone";
    static constexpr auto BASE_NAME = "noname";
    inline static int _createdCount = 0;

protected:
    IdType      m_id{};
    std::string m_name{ BASE_NAME };
    std::int32_t m_battery{ 0 };

public:
    BaseDrone(IdType id, std::string_view name, std::int32_t battery);
    BaseDrone(const BaseDrone&) = delete;
    BaseDrone(BaseDrone&&) noexcept = default;
    BaseDrone& operator=(const BaseDrone&) = delete;
    BaseDrone& operator=(BaseDrone&&) noexcept = default;
    virtual ~BaseDrone() noexcept;

    [[nodiscard]] auto GetId() const -> IdType { return m_id; }
    [[nodiscard]] auto GetName() const -> std::string_view { return m_name; }
    [[nodiscard]] auto GetBattery() const -> std::int32_t { return m_battery; }
    [[nodiscard]] static int GetCreatedCount() { return _createdCount; }

    void Recharge(std::int32_t amount);

    // Невиртуальный метод — для демонстрации раннего связывания
    [[nodiscard]] std::string GetKind() const { return "Базовый дрон"; }

    virtual bool ExecuteTask(Target& target) = 0;
    [[nodiscard]] virtual std::string Describe() const;
    [[nodiscard]] virtual std::unique_ptr<BaseDrone> Clone() const = 0;
};
}
