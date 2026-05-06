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
	// вспомнить что делает explicit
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
	//spaceship???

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

	static unsigned DateToTimestamp(unsigned day, Month month, unsigned year);
	static Date::DateDMY TimestampToDate(unsigned timestamp);  
    static unsigned DaysInMonth(Month month, unsigned year);
    static bool IsLeapYear(unsigned year);
	void UpdateDateDMY();

	static constexpr int MAX_YEAR = 9999;
	static constexpr int MIN_YEAR = 1970;
	static constexpr int MAX_DAYS = 2932896;
	static constexpr int MIN_DAYS = 0;
	static constexpr int DAYS_PER_400Y = 365 * 400 + 97;
	static constexpr int DAYS_PER_100Y = 365 * 100 + 24;
	static constexpr int DAYS_PER_4Y = 365 * 4 + 1;
	static constexpr int DAYS_FROM_MAR_1600_TO_JAN_1970 = 135140;
	static constexpr int DAYS_IN_SHIFTED_MONTH[] = { 31, 30, 31, 30, 31, 31, 30, 31, 30, 31, 31, 29 };

	DateDMY m_dateDMY;
    unsigned m_days;
};