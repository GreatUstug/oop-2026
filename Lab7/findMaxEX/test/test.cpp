#include <gtest/gtest.h>
#include <vector>
#include "../FindMaxEx.h"
#include "../SportsmenExample.h"

TEST(FindMaxExTest, FindMaxByHeight)
{
	std::vector<Athlete> athletes = {
		{ "Ivan Ivanov", 180, 75 },
		{ "Petr Petrov", 195, 85 },
		{ "Sidor Sidorov", 175, 90 },
		{ "Aleksey Alekseyev", 190, 78 }
	};

	Athlete maxByHeight;
	bool result = FindMaxEx(athletes, maxByHeight, CompareByHeight());

	EXPECT_TRUE(result);
	EXPECT_EQ(maxByHeight.height, 195);
	EXPECT_EQ(maxByHeight.fullName, "Petr Petrov");
}

TEST(FindMaxExTest, FindMaxByWeight)
{
	std::vector<Athlete> athletes = {
		{ "Ivan Ivanov", 180, 75 },
		{ "Petr Petrov", 195, 85 },
		{ "Sidor Sidorov", 175, 90 },
		{ "Aleksey Alekseyev", 190, 78 }
	};

	Athlete maxByWeight;
	bool result = FindMaxEx(athletes, maxByWeight, CompareByWeight());

	EXPECT_TRUE(result);
	EXPECT_EQ(maxByWeight.weight, 90);
	EXPECT_EQ(maxByWeight.fullName, "Sidor Sidorov");
}

TEST(FindMaxExTest, EmptyArray)
{
	std::vector<Athlete> athletes;
	Athlete maxValue = { "Default", 0, 0 };
	Athlete original = maxValue;

	bool result = FindMaxEx(athletes, maxValue, CompareByHeight());

	EXPECT_FALSE(result);
	EXPECT_EQ(maxValue.fullName, original.fullName);
	EXPECT_EQ(maxValue.height, original.height);
}

TEST(FindMaxExTest, SingleElement)
{
	std::vector<Athlete> athletes = { { "Only One", 170, 70 } };

	Athlete maxByHeight;
	bool result = FindMaxEx(athletes, maxByHeight, CompareByHeight());

	EXPECT_TRUE(result);
	EXPECT_EQ(maxByHeight.fullName, "Only One");
	EXPECT_EQ(maxByHeight.height, 170);
}

TEST(FindMaxExTest, AllSameHeight)
{
	std::vector<Athlete> athletes = {
		{ "First", 180, 75 },
		{ "Second", 180, 85 },
		{ "Third", 180, 65 }
	};

	Athlete maxByHeight;
	FindMaxEx(athletes, maxByHeight, CompareByHeight());

	EXPECT_EQ(maxByHeight.height, 180);
	EXPECT_EQ(maxByHeight.fullName, "First");
}

TEST(FindMaxExTest, AllSameWeight)
{
	std::vector<Athlete> athletes = {
		{ "First", 180, 80 },
		{ "Second", 175, 80 },
		{ "Third", 190, 80 }
	};

	Athlete maxByWeight;
	FindMaxEx(athletes, maxByWeight, CompareByWeight());

	EXPECT_EQ(maxByWeight.weight, 80);
	EXPECT_EQ(maxByWeight.fullName, "First");
}