#include "Date.h"
#include <stdexcept>
#include <iomanip>
#include <sstream>

Date::Date()
	: m_timestamp(0)
	, m_dateDMY(TimestampToDate(0)) 
{
};

Date::Date(unsigned day, Month month, unsigned year)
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
	m_timestamp = DateToTimestamp(day, month, year);
	m_dateDMY = { day, month, year };
};

Date::Date(unsigned timestamp)
{
	if ( timestamp < MIN_DAYS || timestamp > MAX_DAYS)
	{
		throw std::out_of_range("Timestamp out of range");
	}
	m_timestamp = timestamp;
	m_dateDMY = TimestampToDate(timestamp);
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

unsigned Date::DateToTimestamp(unsigned day, Month month, unsigned year)
{
	unsigned timestamp = 0;

	for (unsigned y = 1970; y < year; ++y)
	{
		timestamp += Date::IsLeapYear(y) ? 366 : 365;
	}

	for (int m = static_cast<int>(Month::JANUARY); m < static_cast<int>(month); ++m)
	{
		timestamp += Date::DaysInMonth(static_cast<Month>(m), year);
	}

	timestamp += day - 1;

	return timestamp;
}

Date::DateDMY Date::TimestampToDate(unsigned timestamp) 
{
	DateDMY result;
	result.year = 1970;
	unsigned remaining = timestamp;
	unsigned daysInYear = IsLeapYear(result.year) ? 366 : 365;
	while (remaining >= daysInYear && result.year < 9999)
	{
		remaining -= daysInYear;
		++result.year;
		daysInYear = IsLeapYear(result.year) ? 366 : 365;
	}

	for (int m = static_cast<int>(Month::JANUARY); m <= static_cast<int>(Month::DECEMBER); ++m)
	{
		unsigned daysInMonth = DaysInMonth(static_cast<Month>(m), result.year);
		if (remaining < daysInMonth)
		{
			result.month = static_cast<Month>(m);
			result.day = remaining + 1;
			return result;
		}
		remaining -= daysInMonth;
	}

	result.month = Month::DECEMBER;
	result.day = 31;
	return result;
};

unsigned Date::GetDay() const 
{
	return m_dateDMY.day;
};

Date::Month Date::GetMonth() const 
{
	return m_dateDMY.month;
};

unsigned Date::GetYear() const 
{
	return m_dateDMY.year;
};

Date::WeekDay Date::GetWeekDay() const 
{
	return WeekDay((m_timestamp + 4) % 7);
};

Date& Date::operator+=(int days)
{
	if (days < 0)
	{
		return *this -= -days;
	}

	if (m_timestamp + days > MAX_DAYS)
	{
		throw std::out_of_range("Date would exceed 31.12.9999");
	}

	m_timestamp += days;
	m_dateDMY = TimestampToDate(m_timestamp);
	return *this;
}

Date& Date::operator-=(int days)
{
	if (days < 0)
	{
		return *this += -days;
	}
	if (m_timestamp - days < MIN_DAYS)
	{
		throw std::out_of_range("Date would exceed 01.01.1970");
	}

	m_timestamp -= days;
	m_dateDMY = TimestampToDate(m_timestamp);
	return *this;
}

Date Date::operator+(int days) const 
{
	Date result = *this;
	result += days;
	return result;
};

Date Date::operator-(int days) const
{
	Date result = *this;
	result -= days;
	return result;
};

int Date::operator-(const Date& other) const
{
	return m_timestamp - other.m_timestamp;
}

Date& Date::operator++() 
{
	return *this += 1;
};

Date& Date::operator--() 
{
	return *this -= 1;
};

Date Date::operator++(int)
{
	Date temp = *this;
	++(*this);
	return temp;
}

Date Date::operator--(int)
{
	Date temp = *this;
	--(*this);
	return temp;
}

bool Date::operator==(const Date& other) const
{
	return m_timestamp == other.m_timestamp;
}

bool Date::operator!=(const Date& other) const
{
	return !(*this == other);
}

bool Date::operator<(const Date& other) const
{
	return m_timestamp < other.m_timestamp;
}

bool Date::operator>(const Date& other) const
{
	return other < *this;
}

bool Date::operator<=(const Date& other) const
{
	return !(other < *this);
}

bool Date::operator>=(const Date& other) const
{
	return !(*this < other);
}