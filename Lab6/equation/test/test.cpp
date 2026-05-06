#include <cmath>
#include <gtest/gtest.h>
#include "../EquationHandler.h"

const double EPS = 1e-9;

// ==================== Тесты для биквадратных уравнений ====================

TEST(BiquadraticTest, FourRoots)
{
	// x^4 - 10x^2 + 9 = 0  -> корни: -3, -1, 1, 3
	EquationRoot4 result = SolveByChangeMethod(1, -10, 9);

	EXPECT_EQ(result.numRoots, 4);
	EXPECT_NEAR(result.roots[0], -3, EPS);
	EXPECT_NEAR(result.roots[1], -1, EPS);
	EXPECT_NEAR(result.roots[2], 1, EPS);
	EXPECT_NEAR(result.roots[3], 3, EPS);
}

TEST(BiquadraticTest, TwoRoots)
{
	// x^4 - 5x^2 + 4 = 0  -> корни: -2, -1, 1, 2
	EquationRoot4 result = SolveByChangeMethod(1, -5, 4);

	EXPECT_EQ(result.numRoots, 4);
	EXPECT_NEAR(result.roots[0], -2, EPS);
	EXPECT_NEAR(result.roots[1], -1, EPS);
	EXPECT_NEAR(result.roots[2], 1, EPS);
	EXPECT_NEAR(result.roots[3], 2, EPS);
}

TEST(BiquadraticTest, OneRoot)
{
	// x^4 = 0  -> корень: 0
	EquationRoot4 result = SolveByChangeMethod(1, 0, 0);

	EXPECT_EQ(result.numRoots, 1);
	EXPECT_NEAR(result.roots[0], 0, EPS);
}

TEST(BiquadraticTest, NoRoots)
{
	// x^4 + 1 = 0  -> нет действительных корней
	EXPECT_THROW(SolveByChangeMethod(1, 0, 1), std::domain_error);
}

TEST(BiquadraticTest, WithZeroRoot)
{
	// x^4 - 4x^2 = 0  -> корни: -2, 0, 2
	EquationRoot4 result = SolveByChangeMethod(1, -4, 0);

	EXPECT_EQ(result.numRoots, 3);
	EXPECT_NEAR(result.roots[0], -2, EPS);
	EXPECT_NEAR(result.roots[1], 0, EPS);
	EXPECT_NEAR(result.roots[2], 2, EPS);
}

// ==================== Тесты для метода Феррари ====================

TEST(FerrariTest, FourRoots)
{
	// x^4 + x^3 - 7x^2 - x + 6 = 0  -> корни: -3, -1, 1, 2
	EquationRoot4 result = SolveByFerrari(1, 1, -7, -1, 6);

	EXPECT_EQ(result.numRoots, 4);
	EXPECT_NEAR(result.roots[0], -3, EPS);
	EXPECT_NEAR(result.roots[1], -1, EPS);
	EXPECT_NEAR(result.roots[2], 1, EPS);
	EXPECT_NEAR(result.roots[3], 2, EPS);
}

TEST(FerrariTest, TwoRoots)
{
	// x^4 - 1 = 0  -> корни: -1, 1
	EquationRoot4 result = SolveByFerrari(1, 0, 0, 0, -1);

	EXPECT_EQ(result.numRoots, 2);
	EXPECT_NEAR(result.roots[0], -1, EPS);
	EXPECT_NEAR(result.roots[1], 1, EPS);
}

TEST(FerrariTest, NoRoots)
{
	// x^4 + 1 = 0  -> нет действительных корней
	EXPECT_THROW(SolveByFerrari(1, 0, 0, 0, 1), std::domain_error);
}

TEST(FerrariTest, BiquadraticViaFerrari)
{
	// x^4 - 10x^2 + 9 = 0  -> q=0, идёт по упрощённому пути
	EquationRoot4 result = SolveByFerrari(1, 0, -10, 0, 9);

	EXPECT_EQ(result.numRoots, 4);
	EXPECT_NEAR(result.roots[0], -3, EPS);
	EXPECT_NEAR(result.roots[1], -1, EPS);
	EXPECT_NEAR(result.roots[2], 1, EPS);
	EXPECT_NEAR(result.roots[3], 3, EPS);
}

// ==================== Тесты для обёртки Solve4 ====================

TEST(Solve4Test, BiquadraticCase)
{
	// b=0 и d=0 -> идёт через биквадратный метод
	EquationRoot4 result = Solve4(1, 0, -10, 0, 9);
	EXPECT_EQ(result.numRoots, 4);
}

TEST(Solve4Test, GeneralCase)
{
	// b != 0 -> идёт через Феррари
	EquationRoot4 result = Solve4(1, 1, -7, -1, 6);
	EXPECT_EQ(result.numRoots, 4);
}

TEST(Solve4Test, ZeroA)
{
	// a = 0 -> исключение
	EXPECT_THROW(Solve4(0, 1, 2, 3, 4), std::invalid_argument);
}

TEST(Solve4Test, NoRoots)
{
	// нет действительных корней
	EXPECT_THROW(Solve4(1, 0, 1, 0, 1), std::domain_error);
}


int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}