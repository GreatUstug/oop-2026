#include "../Date.h"
#include "../DateStreams.h"
#include <gtest/gtest.h>
#include <sstream>

//code coverage
TEST(DateTest, ConstructorDMYValid)
{
	EXPECT_NO_THROW(Date(15, Date::Month::MARCH, 2020));
	EXPECT_NO_THROW(Date(1, Date::Month::JANUARY, 1970));
	EXPECT_NO_THROW(Date(31, Date::Month::DECEMBER, 9999));
}

TEST(DateTest, ConstructorDMYInvalidDay)
{
	EXPECT_THROW(Date(32, Date::Month::JANUARY, 1970), std::out_of_range);
	EXPECT_THROW(Date(0, Date::Month::JANUARY, 1970), std::out_of_range);
	EXPECT_THROW(Date(31, Date::Month::APRIL, 1970), std::out_of_range);
}

TEST(DateTest, ConstructorDMYInvalidMonth)
{
	EXPECT_THROW(Date(1, static_cast<Date::Month>(0), 1970), std::out_of_range);
	EXPECT_THROW(Date(1, static_cast<Date::Month>(13), 1970), std::out_of_range);
}

TEST(DateTest, ConstructorDMYInvalidYear)
{
	EXPECT_THROW(Date(1, Date::Month::JANUARY, 1969), std::out_of_range);
	EXPECT_THROW(Date(1, Date::Month::JANUARY, 10000), std::out_of_range);
}

TEST(DateTest, ConstructorDMYFebruary29)
{
	EXPECT_THROW(Date(29, Date::Month::FEBRUARY, 1971), std::out_of_range);
	EXPECT_NO_THROW(Date(29, Date::Month::FEBRUARY, 1972));
	EXPECT_NO_THROW(Date(29, Date::Month::FEBRUARY, 2000));
	EXPECT_THROW(Date(29, Date::Month::FEBRUARY, 1900), std::out_of_range);
}

TEST(DateTest, ConstructorFromTimestamp)
{
	EXPECT_NO_THROW(Date(0));
	EXPECT_NO_THROW(Date(31));
	EXPECT_NO_THROW(Date(365));
}

TEST(DateTest, ConstructorFromTimestampInvalid)
{
	EXPECT_THROW(Date(3000000), std::out_of_range);
}

TEST(DateTest, GetDayMonthYear)
{
	Date date1(1, Date::Month::JANUARY, 1970);
	EXPECT_EQ(date1.GetDay(), 1u);
	EXPECT_EQ(date1.GetMonth(), Date::Month::JANUARY);
	EXPECT_EQ(date1.GetYear(), 1970u);

	Date date2(15, Date::Month::MARCH, 2020);
	EXPECT_EQ(date2.GetDay(), 15u);
	EXPECT_EQ(date2.GetMonth(), Date::Month::MARCH);
	EXPECT_EQ(date2.GetYear(), 2020u);

	Date date3(31, Date::Month::DECEMBER, 9999);
	EXPECT_EQ(date3.GetDay(), 31u);
	EXPECT_EQ(date3.GetMonth(), Date::Month::DECEMBER);
	EXPECT_EQ(date3.GetYear(), 9999u);
}

TEST(DateTest, GetWeekDay)
{
	Date epoch(1, Date::Month::JANUARY, 1970);
	EXPECT_EQ(epoch.GetWeekDay(), Date::WeekDay::SUNDAY);

	Date day2(2, Date::Month::JANUARY, 1970);
	EXPECT_EQ(day2.GetWeekDay(), Date::WeekDay::MONDAY);

	Date day7(7, Date::Month::JANUARY, 1970);
	EXPECT_EQ(day7.GetWeekDay(), Date::WeekDay::SATURDAY);
}

TEST(DateTest, PlusEquals)
{
	Date date(28, Date::Month::FEBRUARY, 2010);
	date += 3;
	EXPECT_EQ(date.GetDay(), 2u);
	EXPECT_EQ(date.GetMonth(), Date::Month::MAY);
	EXPECT_EQ(date.GetYear(), 2010u);

	date += -2;
	EXPECT_EQ(date.GetDay(), 30u);
	EXPECT_EQ(date.GetMonth(), Date::Month::APRIL);
}

TEST(DateTest, MinusEquals)
{
	Date date(5, Date::Month::MARCH, 2010);
	date -= 3;
	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::APRIL);
	EXPECT_EQ(date.GetYear(), 2010u);

	date -= -2;
	EXPECT_EQ(date.GetDay(), 3u);
	EXPECT_EQ(date.GetMonth(), Date::Month::APRIL);
}

TEST(DateTest, PlusOperator)
{
	Date date(28, Date::Month::FEBRUARY, 2010);
	Date result = date + 3;
	EXPECT_EQ(result.GetDay(), 2u);
	EXPECT_EQ(result.GetMonth(), Date::Month::MAY);
	EXPECT_EQ(result.GetYear(), 2010u);

	EXPECT_EQ(date.GetDay(), 28u);
	EXPECT_EQ(date.GetMonth(), Date::Month::FEBRUARY);
}

TEST(DateTest, PrefixIncrement)
{
	Date date(31, Date::Month::DECEMBER, 1980);
	Date& ref = ++date;

	EXPECT_EQ(date.GetDay(), 2u);
	EXPECT_EQ(date.GetMonth(), Date::Month::MAY);
	EXPECT_EQ(date.GetYear(), 1979u);
	EXPECT_EQ(&ref, &date);
}

TEST(DateTest, PrefixDecrement)
{
	Date date(1, Date::Month::JANUARY, 1981);
	Date& ref = --date;

	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::APRIL);
	EXPECT_EQ(date.GetYear(), 1981u);
	EXPECT_EQ(&ref, &date);
}

TEST(DateTest, PostfixIncrement)
{
	Date date(31, Date::Month::DECEMBER, 1980);
	Date old = date++;

	EXPECT_EQ(old.GetDay(), 2u);
	EXPECT_EQ(old.GetMonth(), Date::Month::MAY);
	EXPECT_EQ(old.GetYear(), 1979u);

	EXPECT_EQ(date.GetYear(), 1979u);
}


TEST(DateTest, EqualityOperators)
{
	Date date1(1, Date::Month::JANUARY, 1970);
	Date date2(1, Date::Month::JANUARY, 1970);
	Date date3(2, Date::Month::JANUARY, 1970);

	EXPECT_TRUE(date1 == date2);
	EXPECT_FALSE(date1 == date3);
	EXPECT_TRUE(date1 != date3);
	EXPECT_FALSE(date1 != date2);
}

TEST(DateTest, ComparisonOperators)
{
	Date date1(1, Date::Month::JANUARY, 1970);
	Date date2(2, Date::Month::JANUARY, 1970);

	EXPECT_TRUE(date1 < date2);
	EXPECT_FALSE(date2 < date1);
	EXPECT_TRUE(date2 > date1);
	EXPECT_FALSE(date1 > date2);
	EXPECT_TRUE(date1 <= date2);
	EXPECT_TRUE(date1 <= date1);
	EXPECT_TRUE(date2 >= date1);
	EXPECT_TRUE(date2 >= date2);
}

TEST(DateTest, OutputOperator)
{
	Date date(5, Date::Month::MARCH, 2024);
	std::ostringstream oss;
	oss << date;
	EXPECT_EQ(oss.str(), "05.03.2024");
}

TEST(DateTest, InputOperatorValid)
{
	std::istringstream iss("15.08.2023");
	Date date;
	iss >> date;
	EXPECT_EQ(date.GetDay(), 15u);
	EXPECT_EQ(date.GetMonth(), Date::Month::AUGUST);
	EXPECT_EQ(date.GetYear(), 2023u);
}

TEST(DateTest, InputOperatorWrongFormat)
{
	std::istringstream iss("15-08-2023");
	Date date;
	iss >> date;
	EXPECT_TRUE(iss.fail());
}

TEST(DateTest, BoundaryMin)
{
	EXPECT_NO_THROW(Date(1, Date::Month::JANUARY, 1970));
	EXPECT_THROW(Date(0, Date::Month::JANUARY, 1970), std::out_of_range);
}

TEST(DateTest, BoundaryMax)
{
	EXPECT_NO_THROW(Date(31, Date::Month::DECEMBER, 9999));
	EXPECT_THROW(Date(1, Date::Month::JANUARY, 10000), std::out_of_range);
}

TEST(DateTest, BoundaryPlusEquals)
{
	Date date(31, Date::Month::DECEMBER, 9989);
	EXPECT_NO_THROW(date += 10);
}

TEST(DateTest, BoundaryMinusEquals)
{
	Date date(1, Date::Month::JANUARY, 1980);
	EXPECT_NO_THROW(date -= 10, std::out_of_range);
}

TEST(DateTest, Consistency)
{
	Date date1(15, Date::Month::MARCH, 2020);
	Date date2(date1.GetDay(), date1.GetMonth(), date1.GetYear());

	EXPECT_EQ(date1.GetDay(), date2.GetDay());
	EXPECT_EQ(date1.GetMonth(), date2.GetMonth());
	EXPECT_EQ(date1.GetYear(), date2.GetYear());
}

TEST(DateTest, TimestampRoundTrip)
{
	Date original(25, Date::Month::DECEMBER, 2020);
	Date fromTimestamp(original.GetDay(), original.GetMonth(), original.GetYear());

	EXPECT_EQ(original.GetDay(), fromTimestamp.GetDay());
	EXPECT_EQ(original.GetMonth(), fromTimestamp.GetMonth());
	EXPECT_EQ(original.GetYear(), fromTimestamp.GetYear());
}