#pragma once

#include <compare>
#include <iosfwd>

class Chips
{
public:
	Chips() = default;

	explicit Chips(long long amount);

	[[nodiscard]] long long GetAmount() const;

	Chips& operator +=(Chips other);
	Chips& operator *=(int factor);

	bool operator == (const Chips&) const = default;
	auto operator <=> (const Chips&) const = default;

	friend std::ostream& operator << (std::ostream& out, const Chips& chips);

private:
	long long m_amount{ 0 };

};

Chips operator+(Chips left, Chips right);
Chips operator*(Chips chips, int factor);
Chips operator*(int factor, Chips chips);

std::ostream& operator<<(std::ostream& out, const Chips& chips);
