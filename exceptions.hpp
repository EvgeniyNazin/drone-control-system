#pragma once
#include <stdexcept>
#include <string>

namespace tactical
{
class NoAmmoException : public std::runtime_error
{
public:
    explicit NoAmmoException(const std::string& droneName)
        : std::runtime_error{"Дрон \"" + droneName + "\" не имеет боекомплекта"}
    {}
};

class LowBatteryException : public std::runtime_error
{
public:
    explicit LowBatteryException(const std::string& droneName)
        : std::runtime_error{"Дрон \"" + droneName + "\" имеет разряженную батарею"}
    {}
};

class TargetAlreadyDestroyedException : public std::runtime_error
{
public:
    explicit TargetAlreadyDestroyedException(const std::string& targetName)
        : std::runtime_error{"Цель \"" + targetName + "\" уже уничтожена"}
    {}
};
}
