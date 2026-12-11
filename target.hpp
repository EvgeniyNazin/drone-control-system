#pragma once
#include <cstdint>
#include <string>
#include <string_view>

namespace tactical
{
enum class Status { Active = 0, Destroyed = 1 };

class Target
{
public:
    using IdType = std::int32_t;

private:
    static constexpr auto TAG       = "target";
    static constexpr auto BASE_NAME = "noname";

    IdType      m_id{};
    std::string m_name{ BASE_NAME };
    Status      m_status{ Status::Active };

public:
    Target(IdType id, std::string_view name);
    Target(const Target&) = delete;
    Target(Target&&) noexcept = default;
    Target& operator=(const Target&) = delete;
    Target& operator=(Target&&) noexcept = default;
    ~Target();

    [[nodiscard]] auto GetId() const -> IdType { return m_id; }
    [[nodiscard]] auto GetName() const -> std::string_view { return m_name; }
    [[nodiscard]] auto GetStatus() const -> Status { return m_status; }
    [[nodiscard]] bool IsDestroyed() const { return m_status == Status::Destroyed; }

    void Destroy();
};
}
