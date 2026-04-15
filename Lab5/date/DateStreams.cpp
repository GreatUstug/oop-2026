#include <iostream>
#include <iomanip>
#include "Date.h"

std::ostream& operator<<(std::ostream& os, Date& date)
{
	os << std::setfill('0')
	   << std::setw(2) << date.GetDay() << "."
	   << std::setw(2) << static_cast<int>(date.GetMonth()) << "."
	   << std::setw(4) << date.GetYear();
	return os;
}

std::istream& operator>>(std::istream& input, Date& date)
{
	unsigned day;
	unsigned month;
	unsigned year;

	if (input >> day && input.get() == '.'
		&& input >> month && input.get() == '.'
		&& input >> year
		&& month >= 1 && month <= 12)
	{
		date = Date(day, Date::Month(month), year);
	}
	else
	{
		input.setstate(std::ios::failbit);
	}

	return input;
}
