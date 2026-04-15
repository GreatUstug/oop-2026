#include "Date.h"
#include <stdexcept>

Date::Date()
	: m_timestamp(0) 
{
};

Date::Date(unsigned day, Month month, unsigned year)
	: m_timestamp(0) 
{
	if (year < 1970 || 9999 < year)
	{
		throw std::out_of_range("Year out of range");
	}

	int monthInt = static_cast<int>(month);
	if (monthInt < 1 || monthInt > 12)
	{
		throw std::out_of_range("Month out of range");
	}

	unsigned maxDay = DaysInMonth(month, year);
	if (day < 1 || day > maxDay)
	{
		throw std::out_of_range("Day out of range");
	}
	m_timestamp = 0;
};

bool Date::IsLeapYear(unsigned year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

unsigned Date::DaysInMonth(Month month, unsigned year)
{
	switch (month)
	{
	case Month::JANUARY:
		return 31;
	case Month::FEBRUARY:
		return IsLeapYear(year) ? 29 : 28;
	case Month::MARCH:
		return 31;
	case Month::APRIL:
		return 30;
	case Month::MAY:
		return 31;
	case Month::JUNE:
		return 30;
	case Month::JULY:
		return 31;
	case Month::AUGUST:
		return 31;
	case Month::SEPTEMBER:
		return 30;
	case Month::OCTOBER:
		return 31;
	case Month::NOVEMBER:
		return 30;
	case Month::DECEMBER:
		return 31;
	}
	return 0;
}