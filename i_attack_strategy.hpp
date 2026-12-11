#pragma once
#include <string>

namespace tactical
{
class IAttackStrategy
{
public:
    virtual ~IAttackStrategy() = default;
    [[nodiscard]] virtual std::string Execute(int ammo, int battery) const = 0;
    [[nodiscard]] virtual std::string GetName() const = 0;
};
}
