
#include "chips.hpp"
#include <ostream>


Chips::Chips(long long amount)
	: m_amount{ amount }
{
}

long long Chips::GetAmount() const
{
	return m_amount;
}

Chips& Chips:: operator +=(Chips other)
{
	m_amount += other.m_amount;

	return *this;
}

Chips&Chips:: operator *=(int factor)
{
	m_amount *= factor;

	return *this;
}

Chips operator+(Chips left, Chips right)
{
	left += right;
	return left;
}
Chips operator*(Chips chips, int factor)
{
	chips *= factor;
	return chips;
}
Chips operator*(int factor, Chips chips)
{
	return  chips*factor;
}

std::ostream& operator<<(std::ostream& out, const Chips& chips)
{
	return out << chips.m_amount << " фишек";
}