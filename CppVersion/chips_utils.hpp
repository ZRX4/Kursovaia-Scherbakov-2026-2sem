#pragma once

#include "chips.hpp"
#include <algorithm>
#include <array>
#include <span>

inline const std::array<Chips, 2> BLINDS{ Chips{50}, Chips{100} };

[[nodiscard]] inline Chips Sum(std::span<const Chips> amounts)
{
	Chips total{};
	std::ranges::for_each(amounts, [&total](Chips amount) { total += amount;} );
	return total;
}