#pragma once
#include <compare>
#include <cstdint>
#include <iomanip>
#include <iostream>

namespace tactical
{
class Credits
{
private:
    long long m_kopecks{ 0 };

    // Приватный конструктор для внутренних операций
    explicit Credits(long long kopecks) : m_kopecks{ kopecks } {}

public:
    Credits() = default;
    explicit Credits(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks }
    {}

    // Составное присваивание — метод
    Credits& operator+=(Credits other)
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    Credits& operator-=(Credits other)
    {
        m_kopecks -= other.m_kopecks;
        return *this;
    }

    // Бинарные операторы — свободные функции
    friend Credits operator+(Credits left, Credits right)
    {
        left += right;
        return left;
    }

    friend Credits operator-(Credits left, Credits right)
    {
        left -= right;
        return left;
    }

    friend Credits operator*(Credits price, int count)
    {
        return Credits{ price.m_kopecks * count };
    }

    friend Credits operator*(int count, Credits price)
    {
        return price * count;
    }

    // Все шесть сравнений через <=>
    auto operator<=>(const Credits&) const = default;

    // Вывод в поток — friend, т.к. нужен доступ к m_kopecks
    friend std::ostream& operator<<(std::ostream& out, Credits money)
    {
        bool negative = money.m_kopecks < 0;
        long long abs_kopecks = negative ? -money.m_kopecks : money.m_kopecks;
        if (negative) out << "-";
        out << abs_kopecks / 100 << ","
            << std::setw(2) << std::setfill('0') << abs_kopecks % 100
            << std::setfill(' ') << " руб.";
        return out;
    }

    [[nodiscard]] long long GetKopecks() const { return m_kopecks; }
};
}
