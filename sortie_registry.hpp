#pragma once
#include <algorithm>
#include <utility>
#include <vector>
#include "sortie.hpp"

namespace tactical
{
class SortieRegistry
{
private:
    int m_graceDamage{ 3 }; // льготный порог повреждений
    std::vector<Sortie> m_sorties{};

public:
    void Add(Sortie sortie) { m_sorties.push_back(std::move(sortie)); }

    // Захват [this]: лямбда видит поле объекта
    [[nodiscard]] long CountDamaged() const
    {
        return std::ranges::count_if(m_sorties, [this](const Sortie& s) {
            return s.damage > m_graceDamage;
        });
    }
};
}
