#pragma once
#include <functional>
#include <utility>
#include "credits.hpp"

namespace tactical
{
// Поведение в поле std::function (сравнение с объектом поведения ЛР 5)
class RepairCalculator
{
private:
    std::function<Credits(int)> m_policy{};

public:
    explicit RepairCalculator(std::function<Credits(int)> policy)
        : m_policy{ std::move(policy) } {}

    void SetPolicy(std::function<Credits(int)> policy) { m_policy = std::move(policy); }

    [[nodiscard]] Credits CostFor(int damage) const { return m_policy(damage); }
};
}
