#pragma once


class Date
{
public:
	enum class Month
	{
		JANUARY = 1,
		FEBRUARY,
		MARCH,
		APRIL,
		MAY,
		JUNE,
		JULY,
		AUGUST,
		SEPTEMBER,
		OCTOBER,
		NOVEMBER,
		DECEMBER
	};

	enum class WeekDay
	{
		SUNDAY = 0,
		MONDAY,
		TUESDAY,
		WEDNESDAY,
		THURSDAY,
		FRIDAY,
		SATURDAY
	};

	Date();
    Date(unsigned day, Month month, unsigned year);
    explicit Date(unsigned timestamp);
    
    unsigned GetDay()const;
    Month GetMonth()const;
    unsigned GetYear()const;
    WeekDay GetWeekDay()const;

	Date& operator+=(int days);
	Date& operator-=(int days);
	Date operator+(int days) const;
	Date operator-(int days) const;
	int operator-(const Date& other) const;
	Date& operator++();
	Date& operator--();
	Date operator++(int);
	Date operator--(int);

	bool operator==(const Date& other) const;
	bool operator!=(const Date& other) const;
	bool operator<(const Date& other) const;
	bool operator>(const Date& other) const;
	bool operator<=(const Date& other) const;
	bool operator>=(const Date& other) const;

private:
	struct DateDMY
	{
		unsigned day;
		Month month;
		unsigned year;
	};
	static const int MAX_DAYS = 2932896;
	static const int MIN_DAYS = 0;
	static unsigned DateToTimestamp(unsigned day, Month month, unsigned year);
	static Date::DateDMY TimestampToDate(unsigned timestamp);  
    static unsigned DaysInMonth(Month month, unsigned year);
    static bool IsLeapYear(unsigned year);
	DateDMY m_dateDMY;
    unsigned m_timestamp;
};