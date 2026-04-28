#include "Date.h"
#include <stdexcept>

Date::Date()
	: m_days(0)
	, m_dateDMY(TimestampToDate(0)) 
{
};

Date::Date(unsigned day, Month month, unsigned year)
{
	// константы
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
	m_days = DateToTimestamp(day, month, year);
	m_dateDMY = { day, month, year };
};

Date::Date(unsigned timestamp)
{
	if ( timestamp < MIN_DAYS || timestamp > MAX_DAYS)
	{
		throw std::out_of_range("Timestamp out of range");
	}
	m_days = timestamp;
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
	unsigned monthNum = static_cast<unsigned>(month);

	unsigned shiftedMonth = monthNum + 9;
	if (shiftedMonth > 12)
	{
		shiftedMonth -= 12;
		year--;
	}

	unsigned yearsFrom1600 = year - 1600;

	unsigned cycles400Y = yearsFrom1600 / 400;
	unsigned remYears = yearsFrom1600 % 400;
	unsigned cycles100Y = remYears / 100;
	remYears %= 100;
	unsigned cycles4Y = remYears / 4;
	remYears %= 4;

	unsigned days = cycles400Y * DAYS_PER_400Y
		+ cycles100Y * DAYS_PER_100Y
		+ cycles4Y * DAYS_PER_4Y
		+ remYears * 365;

	days += DAYS_IN_SHIFTED_MONTH[shiftedMonth - 1];
	days += day;

	return days - DAYS_FROM_MAR_1600_TO_JAN_1970;
}

Date::DateDMY Date::TimestampToDate(unsigned timestamp)
{
	unsigned shiftedTimestamp = DAYS_FROM_MAR_1600_TO_JAN_1970 + timestamp;

	unsigned cycles400Y = shiftedTimestamp / DAYS_PER_400Y;
	unsigned remaining = shiftedTimestamp % DAYS_PER_400Y;

	unsigned cycles100Y = remaining / DAYS_PER_100Y;
	if (cycles100Y == 4)
		cycles100Y = 3;
	remaining -= cycles100Y * DAYS_PER_100Y;

	unsigned cycles4Y = remaining / DAYS_PER_4Y;
	remaining -= cycles4Y * DAYS_PER_4Y;

	unsigned remYears = remaining / 365;
	if (remYears == 4)
		remYears = 3;
	remaining -= remYears * 365;

	unsigned year = 1600 + remYears + 400 * cycles400Y
		+ 100 * cycles100Y + 4 * cycles4Y;

	unsigned monthIndex = 0;
	for (int i = 0; i < 12; i++)
	{
		if (remaining < DAYS_IN_SHIFTED_MONTH[i])
		{
			monthIndex = i;
			break;
		}
		remaining -= DAYS_IN_SHIFTED_MONTH[i];
	}

	if (monthIndex >= 10)
	{
		monthIndex -= 12;
		year++;
	}

	return { remaining + 1, static_cast<Month>(monthIndex + 3), year };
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
	return WeekDay((m_days + 4) % 7);
};

void Date::UpdateDateDMY() 
{
	m_dateDMY = TimestampToDate(m_days);
};

Date& Date::operator+=(int days)
{
	if (days < 0)
	{
		return *this -= -days;
	}

	if (m_days + days > MAX_DAYS)
	{
		throw std::out_of_range("Date would exceed 31.12.9999");
	}

	m_days += days;
	UpdateDateDMY();
	return *this;
}

Date& Date::operator-=(int days)
{
	if (days < 0)
	{
		return *this += -days;
	}
	if (m_days - days < MIN_DAYS)
	{
		throw std::out_of_range("Date would exceed 01.01.1970");
	}

	m_days -= days;
	UpdateDateDMY();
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
	return m_days - other.m_days;
}

Date& Date::operator++() 
{
	return *this += 1;
};

Date& Date::operator--() 
{
	return *this -= 1;
};


//this изменять вместо копии
Date Date::operator++(int)
{
	Date temp = *this;
	++(temp);
	return temp;
}

Date Date::operator--(int)
{
	Date temp = *this;
	--(temp);
	return temp;
}

bool Date::operator==(const Date& other) const
{
	return m_days == other.m_days;
}

bool Date::operator!=(const Date& other) const
{
	return m_days != other.m_days;
}

bool Date::operator<(const Date& other) const
{
	return m_days < other.m_days;
}

bool Date::operator>(const Date& other) const
{
	return m_days > other.m_days;
}

bool Date::operator<=(const Date& other) const
{
	return m_days <= other.m_days;
}

bool Date::operator>=(const Date& other) const
{
	return m_days >= other.m_days;
}