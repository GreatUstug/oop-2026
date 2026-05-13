#include "../EquationHandler.h"
#include <gtest/gtest.h>
#include <sstream>
#include <string>

// ==================== Вспомогательная функция ====================

void RunTest(const std::string& input, const std::string& expectedOutput)
{
	std::istringstream in(input);
	std::ostringstream out;

	EquationHandler(in, out);

	EXPECT_EQ(out.str(), expectedOutput);
}

// ==================== Тесты для биквадратных уравнений ====================

TEST(EquationHandlerTest, BiquadraticFourRoots)
{
	// x^4 - 10x^2 + 9 = 0  -> корни: -3 -1 1 3
	RunTest("1 0 -10 0 9\n", "-3 -1 1 3\n");
}

TEST(EquationHandlerTest, BiquadraticTwoRoots)
{
	// x^4 - 4x^2 = 0  -> корни: -2 0 2
	RunTest("1 0 -4 0 0\n", "-2 0 2\n");
}

TEST(EquationHandlerTest, BiquadraticOneRoot)
{
	// x^4 = 0  -> корень: 0
	RunTest("1 0 0 0 0\n", "0\n");
}

TEST(EquationHandlerTest, BiquadraticNoRoots)
{
	// x^4 + 1 = 0
	RunTest("1 0 0 0 1\n", "The equation has no real roots\n");
}

TEST(EquationHandlerTest, BiquadraticWithNegativeA)
{
	// -x^4 + 10x^2 - 9 = 0  -> корни: -3 -1 1 3
	RunTest("-1 0 10 0 -9\n", "-3 -1 1 3\n");
}

// ==================== Тесты для общего метода Феррари ====================

TEST(EquationHandlerTest, FerrariFourRoots)
{
	// x^4 + x^3 - 7x^2 - x + 6 = 0  -> корни: -3 -1 1 2
	RunTest("1 1 -7 -1 6\n", "-3 -1 1 2\n");
}

TEST(EquationHandlerTest, FerrariTwoRoots)
{
	// x^4 - 1 = 0  -> корни: -1 1
	RunTest("1 0 0 0 -1\n", "-1 1\n");
}

TEST(EquationHandlerTest, FerrariNoRoots)
{
	// x^4 + 1 = 0
	RunTest("1 0 0 0 1\n", "The equation has no real roots\n");
}

TEST(EquationHandlerTest, FerrariWithFractionalRoots)
{
	// 2x^4 - 5x^2 - 3 = 0 (биквадратное, но через Феррари)
	RunTest("2 0 -5 0 -3\n", "The equation has no real roots\n");
}

// ==================== Тесты на обработку ошибок ====================

TEST(EquationHandlerTest, ZeroA)
{
	// a = 0 -> исключение
	RunTest("0 1 2 3 4\n", "The koef of bisquare root must be not equal 0\n");
}

TEST(EquationHandlerTest, WrongNumberOfCoefficients)
{
	// Меньше 5 коэффициентов
	RunTest("1 2 3\n", "The count of koefs to this equation must be 5\n");
}

TEST(EquationHandlerTest, MoreThan5Coefficients)
{
	// Больше 5 коэффициентов
	RunTest("1 2 3 4 5 6\n", "The count of koefs to this equation must be 5\n");
}

TEST(EquationHandlerTest, InvalidCoefficient)
{
	// Коэффициент не число
	RunTest("1 2 abc 4 5\n", "The koef of equalition must be a number!\n");
}

TEST(EquationHandlerTest, EmptyLine)
{
	// Пустая строка игнорируется
	RunTest("\n1 0 -10 0 9\n", "-3 -1 1 3\n");
}

TEST(EquationHandlerTest, MultipleLines)
{
	// Несколько уравнений подряд
	std::string input = "1 0 -10 0 9\n1 0 0 0 -1\n1 0 0 0 1\n";
	std::string expected = "-3 -1 1 3\n-1 1\nThe equation has no real roots\n";
	RunTest(input, expected);
}

TEST(EquationHandlerTest, WhitespaceHandling)
{
	// Лишние пробелы и табуляции
	RunTest("  1   0   -10   0   9  \n", "-3 -1 1 3\n");
}

TEST(EquationHandlerTest, NegativeA)
{
	// -x^4 + 2x^2 - 1 = 0 -> -(x^2 - 1)^2 = 0 -> корни: -1, 1
	RunTest("-1 0 2 0 -1\n", "-1 1\n");
}

// ==================== Граничные случаи ====================

TEST(EquationHandlerTest, ZeroEquation)
{
	// Все коэффициенты нулевые (a=0, но a=0 уже ловится)
	RunTest("0 0 0 0 0\n", "The koef of bisquare root must be not equal 0\n");
}

TEST(EquationHandlerTest, VerySmallCoefficients)
{
	// x^4 - 0.0001x^2 = 0  -> корни: -0.01, 0, 0.01
	RunTest("1 0 -0.0001 0 0\n", "-0.01 0 0.01\n");
}

// ==================== Главная функция ====================

int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}