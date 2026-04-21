#include "../Date.h"
#include "../DateStreams.h"
#include <gtest/gtest.h>
#include <sstream>

TEST(DateTest, DefaultConstructor)
{
	Date date;
	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::JANUARY);
	EXPECT_EQ(date.GetYear(), 1970u);
	EXPECT_EQ(date.GetWeekDay(), Date::WeekDay::THURSDAY);
}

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
	EXPECT_EQ(epoch.GetWeekDay(), Date::WeekDay::THURSDAY);

	Date day2(2, Date::Month::JANUARY, 1970);
	EXPECT_EQ(day2.GetWeekDay(), Date::WeekDay::FRIDAY);

	Date day7(7, Date::Month::JANUARY, 1970);
	EXPECT_EQ(day7.GetWeekDay(), Date::WeekDay::WEDNESDAY);
}

TEST(DateTest, PrefixIncrement)
{
	Date date(31, Date::Month::DECEMBER, 1970);
	++date;
	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::JANUARY);
	EXPECT_EQ(date.GetYear(), 1971u);
}

TEST(DateTest, PostfixIncrement)
{
	Date date(31, Date::Month::DECEMBER, 1970);
	Date old = date++;

	EXPECT_EQ(old.GetDay(), 31u);
	EXPECT_EQ(old.GetMonth(), Date::Month::DECEMBER);
	EXPECT_EQ(old.GetYear(), 1970u);

	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::JANUARY);
	EXPECT_EQ(date.GetYear(), 1971u);
}

TEST(DateTest, PrefixDecrement)
{
	Date date(1, Date::Month::JANUARY, 1971);
	--date;
	EXPECT_EQ(date.GetDay(), 31u);
	EXPECT_EQ(date.GetMonth(), Date::Month::DECEMBER);
	EXPECT_EQ(date.GetYear(), 1970u);
}

TEST(DateTest, PostfixDecrement)
{
	Date date(1, Date::Month::JANUARY, 1971);
	Date old = date--;

	EXPECT_EQ(old.GetDay(), 1u);
	EXPECT_EQ(old.GetMonth(), Date::Month::JANUARY);
	EXPECT_EQ(old.GetYear(), 1971u);

	EXPECT_EQ(date.GetDay(), 31u);
	EXPECT_EQ(date.GetMonth(), Date::Month::DECEMBER);
	EXPECT_EQ(date.GetYear(), 1970u);
}

TEST(DateTest, PlusEquals)
{
	Date date(28, Date::Month::FEBRUARY, 2010);
	date += 3;
	EXPECT_EQ(date.GetDay(), 3u);
	EXPECT_EQ(date.GetMonth(), Date::Month::MARCH);
	EXPECT_EQ(date.GetYear(), 2010u);

	date += -2;
	EXPECT_EQ(date.GetDay(), 1u);
	EXPECT_EQ(date.GetMonth(), Date::Month::MARCH);
}

TEST(DateTest, MinusEquals)
{
	Date date(1, Date::Month::MARCH, 2010);
	date -= 2;
	EXPECT_EQ(date.GetDay(), 27u);
	EXPECT_EQ(date.GetMonth(), Date::Month::FEBRUARY);
	EXPECT_EQ(date.GetYear(), 2010u);

	date -= -3;
	EXPECT_EQ(date.GetDay(), 2u);
	EXPECT_EQ(date.GetMonth(), Date::Month::MARCH);
}

TEST(DateTest, BinaryPlus)
{
	Date date(28, Date::Month::FEBRUARY, 2010);
	Date result = date + 3;
	EXPECT_EQ(result.GetDay(), 3u);
	EXPECT_EQ(result.GetMonth(), Date::Month::MARCH);
	EXPECT_EQ(result.GetYear(), 2010u);

	EXPECT_EQ(date.GetDay(), 28u);
}

TEST(DateTest, BinaryMinus)
{
	Date date(1, Date::Month::MARCH, 2010);
	Date result = date - 2;
	EXPECT_EQ(result.GetDay(), 27u);
	EXPECT_EQ(result.GetMonth(), Date::Month::FEBRUARY);
}

TEST(DateTest, DifferenceBetweenDates)
{
	Date date1(1, Date::Month::JANUARY, 2010);
	Date date2(30, Date::Month::DECEMBER, 2009);
	int diff = date1 - date2;
	EXPECT_EQ(diff, 2);

	int diff2 = date2 - date1;
	EXPECT_EQ(diff2, -2);
}

TEST(DateTest, EqualityOperators)
{
	Date date1(1, Date::Month::JANUARY, 1970);
	Date date2(1, Date::Month::JANUARY, 1970);
	Date date3(2, Date::Month::JANUARY, 1970);

	EXPECT_TRUE(date1 == date2);
	EXPECT_FALSE(date1 == date3);
	EXPECT_TRUE(date1 != date3);
}

TEST(DateTest, ComparisonOperators)
{
	Date date1(1, Date::Month::JANUARY, 1970);
	Date date2(2, Date::Month::JANUARY, 1970);

	EXPECT_TRUE(date1 < date2);
	EXPECT_TRUE(date2 > date1);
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

TEST(DateTest, BoundaryIncrement)
{
	Date date(31, Date::Month::DECEMBER, 9999);
	EXPECT_THROW(++date, std::out_of_range);
}

TEST(DateTest, Consistency)
{
	Date date1(15, Date::Month::MARCH, 2020);
	Date date2(date1.GetDay(), date1.GetMonth(), date1.GetYear());

	EXPECT_EQ(date1.GetDay(), date2.GetDay());
	EXPECT_EQ(date1.GetMonth(), date2.GetMonth());
	EXPECT_EQ(date1.GetYear(), date2.GetYear());
}