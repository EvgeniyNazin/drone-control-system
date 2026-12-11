#pragma once
#include "i_attack_strategy.hpp"

namespace tactical
{
class PrecisionAttackStrategy final : public IAttackStrategy
{
public:
    [[nodiscard]] std::string Execute(int ammo, int battery) const override;
    [[nodiscard]] std::string GetName() const override;
};
}
