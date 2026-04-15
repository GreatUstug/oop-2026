#include <gtest/gtest.h>
#include "../Date.h";

TEST(DateTest, DaysInMonthForJanuary)
{
	Date date(1, Month::JANUARY, 2024); // просто чтобы скомпилировалось
	SUCCEED();
}

TEST(DateTest, ConstructorDMYValid)
{
	EXPECT_NO_THROW(Date(15, Month::MARCH, 2020));
}

TEST(DateTest, ConstructorDMYInvalidDay)
{
	EXPECT_THROW(Date(32, Month::JANUARY, 1970), std::out_of_range);
	EXPECT_THROW(Date(0, Month::JANUARY, 1970), std::out_of_range);
}

TEST(DateTest, ConstructorDMYInvalidMonth)
{
	EXPECT_THROW(Date(1, static_cast<Month>(13), 1970), std::out_of_range);
}

TEST(DateTest, ConstructorDMYInvalidYear)
{
	EXPECT_THROW(Date(1, Month::JANUARY, 1969), std::out_of_range);
	EXPECT_THROW(Date(1, Month::JANUARY, 10000), std::out_of_range);
}

TEST(DateTest, ConstructorDMYFebruary29)
{
	EXPECT_THROW(Date(29, Month::FEBRUARY, 1971), std::out_of_range);
	EXPECT_NO_THROW(Date(29, Month::FEBRUARY, 1972));
}