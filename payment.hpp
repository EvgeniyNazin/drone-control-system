#pragma once
#include <string>
#include <variant>
#include "credits.hpp"

namespace tactical
{
struct Cash   { Credits amount{}; };
struct Card   { Credits amount{}; std::string lastDigits{}; };
struct Waiver { std::string reason{}; };

using Payment = std::variant<Cash, Card, Waiver>;

// Собирает лямбды в один набор перегрузок для std::visit
template<typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};
}
