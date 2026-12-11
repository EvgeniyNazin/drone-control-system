#include "precision_attack_strategy.hpp"

namespace tactical
{
std::string PrecisionAttackStrategy::Execute(int ammo, int battery) const
{
    return "Точечная атака (БК: " + std::to_string(ammo) + 
           ", батарея: " + std::to_string(battery) + ")";
}

std::string PrecisionAttackStrategy::GetName() const
{
    return "Точечная";
}
}
