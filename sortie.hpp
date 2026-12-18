#pragma once
#include <array>
#include <span>
#include <string>
#include "credits.hpp"

namespace tactical
{
// Запись о вылете (аналог Loan из памятки)
struct Sortie
{
    std::string drone{};
    std::string target{};
    int  damage{ 0 };        // уровень повреждений
    bool completed{ false }; // вылет завершён
};

enum class ServiceCategory { Standard = 0, Allied = 1, Warranty = 2 };

// std::array: размер фиксирован — три категории, всегда три
inline const std::array<Credits, 3> REPAIR_RATE{ Credits{ 10 }, Credits{ 5 }, Credits{ 0 } };

[[nodiscard]] inline Credits RepairRate(ServiceCategory category)
{
    return REPAIR_RATE[static_cast<std::size_t>(category)];
}

// std::span: одна функция для array, vector и их части
[[nodiscard]] inline Credits Total(std::span<const Credits> amounts)
{
    Credits sum{};
    for (const Credits amount : amounts) { sum += amount; }
    return sum;
}
}
