#include "../EquationHandler.h"
#include <gtest/gtest.h>
#include <sstream>
#include <string>

void RunTest(const std::string& input, const std::string& expectedOutput)
{
	std::istringstream in(input);
	std::ostringstream out;

	EquationHandler(in, out);

	EXPECT_EQ(out.str(), expectedOutput);
}

TEST(ValidEquations, OnlyLeadingMember)
{
	RunTest("1 0 0 0 0\n", "0\n");
}

TEST(ValidEquations, LeadedTwoDifferentRealRoots)
{
	RunTest("1 -1396 78293 781930 9225330\n", "69 1337\n");
}

TEST(ValidEquations, UnLeadedTwoDifferentRealRoots)
{
	RunTest("0.2 -279.2 15658.6 156386 1845066\n", "69 1337\n");
}

TEST(ValidEquations, FourEqualRealRoots)
{
	RunTest("1 -4 6 -4 1\n", "1\n");
}

TEST(ValidEquations, TwoDifferentAndTwoEqualRealRoots)
{
	RunTest("1 -141 5177 -14559 9522\n", "1 2 69\n");
}

TEST(ValidEquations, FourDifferentRealRoots)
{
	RunTest("1 -10 35 -50 24\n", "1 2 3 4\n");
}

TEST(ValidEquations, ZeroLeadingCoefficient)
{
	RunTest("0 1 2 3 4\n", "The koef of bisquare root must be not equal 0.000000\n");
}

TEST(ValidEquations, WrongNumberOfCoefficients)
{
	RunTest("1 2 3\n", "The count of koefs to this equation must be 5\n");
}

TEST(ValidEquations, MoreThan5Coefficients)
{
	RunTest("1 2 3 4 5 6\n", "The count of koefs to this equation must be 5\n");
}

TEST(ValidEquations, InvalidCoefficient)
{
	RunTest("1 2 abc 4 5\n", "The koef of equalition must be a number!\n");
}

TEST(ValidEquations, EmptyLine)
{
	RunTest("\n1 -10 35 -50 24\n", "1 2 3 4\n");
}

TEST(ValidEquations, MultipleLines)
{
	std::string input = "1 -10 35 -50 24\n1 -4 6 -4 1\n1 0 0 0 1\n";
	std::string expected = "1 2 3 4\n1\nThe equation has no real roots\n";
	RunTest(input, expected);
}

TEST(ValidEquations, WhitespaceHandling)
{
	RunTest("  1   -10   35   -50   24  \n", "1 2 3 4\n");
}

TEST(ValidEquations, NegativeLeadingCoefficient)
{
	RunTest("-1 0 10 0 -9\n", "-3 -1 1 3\n");
}

TEST(ValidEquations, VerySmallCoefficients)
{
	RunTest("1 0 -0.0001 0 0\n", "-0.01 0 0.01\n");
}

TEST(ValidEquations, FerrariNoRoots)
{
	RunTest("1 0 0 0 1\n", "The equation has no real roots\n");
}

TEST(ValidEquations, ByChangeRoots)
{
	RunTest("2 0 -5 0 -3\n", "-1.73205 1.73205\n");
}

int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}