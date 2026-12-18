#include "standard_attack_strategy.hpp"

namespace tactical
{
std::string StandardAttackStrategy::Execute(int ammo, int /*battery*/) const
{
    return "Стандартная атака (БК: " + std::to_string(ammo) + ")";
}

std::string StandardAttackStrategy::GetName() const
{
    return "Стандартная";
}
}
