#pragma once
#include <string>

namespace tactical
{
class IRepairable
{
public:
    virtual ~IRepairable() = default;
    virtual void Repair() = 0;
    [[nodiscard]] virtual bool NeedsRepair() const = 0;
    [[nodiscard]] virtual std::string GetRepairStatus() const = 0;
};
}
