#include "target.hpp"
#include <iostream>

namespace tactical
{
Target::Target(IdType id, std::string_view name)
    : m_id{ id }
    , m_name{ name.empty() ? BASE_NAME : std::string{name} }
    , m_status{ Status::Active }
{
    std::cout << "[" << TAG << "] Создана: " << m_name << "\n";
}

Target::~Target()
{
    std::cout << "[" << TAG << "] Уничтожена: " << m_name << "\n";
}

void Target::Destroy()
{
    if (m_status == Status::Destroyed)
    {
        std::cout << "[" << TAG << "] Правило: цель \"" << m_name << "\" уже уничтожена.\n";
        return;
    }
    m_status = Status::Destroyed;
    std::cout << "[" << TAG << "] Действие: цель \"" << m_name << "\" уничтожена.\n";
}
}
