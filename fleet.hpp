#pragma once
#include <algorithm>
#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "base_drone.hpp"

namespace tactical
{
template<typename T>
requires std::derived_from<T, BaseDrone>
class DroneFleet
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_drones{};

public:
    explicit DroneFleet(std::string_view name) : m_name{ name } {}

    void Add(std::unique_ptr<T> drone)
    {
        m_drones.push_back(std::move(drone));
    }

    [[nodiscard]] std::size_t Size() const { return m_drones.size(); }

    T& operator[](std::size_t index) { return *m_drones.at(index); }
    const T& operator[](std::size_t index) const { return *m_drones.at(index); }

    [[nodiscard]] std::size_t CountAvailable() const
    {
        std::size_t count = 0;
        for (const auto& drone : m_drones)
        {
            if (drone->GetBattery() > 0) ++count;
        }
        return count;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_drones, {});
    }

    // Шаблонный метод: свой параметр U, помимо T
    template<typename U>
    requires std::derived_from<U, T>
    void TakeAll(DroneFleet<U>& other)
    {
        for (auto& drone : other.ReleaseAll())
        {
            m_drones.push_back(std::move(drone));
        }
    }

    [[nodiscard]] const std::string& GetName() const { return m_name; }
};

// Перегрузка функций поиска
inline const BaseDrone* FindDrone(
    const std::vector<std::shared_ptr<BaseDrone>>& fleet,
    std::string_view name)
{
    for (const auto& drone : fleet)
    {
        if (drone->GetName() == name) return drone.get();
    }
    return nullptr;
}

inline const BaseDrone* FindDrone(
    const std::vector<std::shared_ptr<BaseDrone>>& fleet,
    BaseDrone::IdType id)
{
    for (const auto& drone : fleet)
    {
        if (drone->GetId() == id) return drone.get();
    }
    return nullptr;
}

// Шаблонная функция с концептом
template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<Numeric T>
[[nodiscard]] double BatteryPercent(T current, T max)
{
    if (max == 0) throw std::invalid_argument{ "BatteryPercent: max == 0" };
    return 100.0 * static_cast<double>(current) / static_cast<double>(max);
}
}
