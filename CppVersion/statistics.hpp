#pragma once

#include <concepts>
#include <stdexcept>

// концепт: тип Ч целое число или число с плавающей точкой
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole==0)
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }

    else
    {
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }
}