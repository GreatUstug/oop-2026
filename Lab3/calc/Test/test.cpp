#include "../Calculator.h"
#include <cmath>
#include <gtest/gtest.h>

// var

TEST(CalculatorTest, CreateVariable)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Var("x"));
}

TEST(CalculatorTest, CreateVariable_Duplicate)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Var("x"));
	EXPECT_THROW(calc.Var("x"), std::runtime_error);
}

TEST(CalculatorTest, CreateVariable_InvalidName)
{
	Calculator calc;

	EXPECT_THROW(calc.Var(""), std::runtime_error);
	EXPECT_THROW(calc.Var("123"), std::runtime_error);
	EXPECT_THROW(calc.Var("x-y"), std::runtime_error);
}

// ============== Тесты для let ==============

TEST(CalculatorTest, LetWithNumber)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Let("x", "42.5"));
	EXPECT_DOUBLE_EQ(calc.Print("x"), 42.5);
}

TEST(CalculatorTest, LetWithInteger)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Let("x", "100"));
	EXPECT_DOUBLE_EQ(calc.Print("x"), 100.0);
}

TEST(CalculatorTest, LetWithNegativeNumber)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Let("x", "-15.75"));
	EXPECT_DOUBLE_EQ(calc.Print("x"), -15.75);
}

TEST(CalculatorTest, LetWithVariable)
{
	Calculator calc;

	calc.Let("x", "10");
	EXPECT_NO_THROW(calc.Let("y", "x"));
	EXPECT_DOUBLE_EQ(calc.Print("y"), 10.0);
}

TEST(CalculatorTest, LetWithVariableNotExists)
{
	Calculator calc;

	EXPECT_THROW(calc.Let("x", "y"), std::runtime_error);
	// Проверяем, что x не была создана
	EXPECT_THROW(calc.Print("x"), std::runtime_error);
}

TEST(CalculatorTest, LetWithInvalidIdentifier)
{
	Calculator calc;

	EXPECT_THROW(calc.Let("123", "5"), std::runtime_error);
	EXPECT_THROW(calc.Let("x-y", "5"), std::runtime_error);
	EXPECT_THROW(calc.Let("", "5"), std::runtime_error);
}

TEST(CalculatorTest, LetOverwriteVariable)
{
	Calculator calc;

	calc.Let("x", "10");
	EXPECT_DOUBLE_EQ(calc.Print("x"), 10.0);

	calc.Let("x", "20");
	EXPECT_DOUBLE_EQ(calc.Print("x"), 20.0);
}

TEST(CalculatorTest, LetChainAssignment)
{
	Calculator calc;

	calc.Let("a", "5");
	calc.Let("b", "a");
	calc.Let("c", "b");

	EXPECT_DOUBLE_EQ(calc.Print("a"), 5.0);
	EXPECT_DOUBLE_EQ(calc.Print("b"), 5.0);
	EXPECT_DOUBLE_EQ(calc.Print("c"), 5.0);
}

// ============== Тесты для print ==============

TEST(CalculatorTest, PrintVariable)
{
	Calculator calc;

	calc.Let("x", "42.5");
	EXPECT_DOUBLE_EQ(calc.Print("x"), 42.5);
}

TEST(CalculatorTest, PrintNotExists)
{
	Calculator calc;

	EXPECT_THROW(calc.Print("x"), std::runtime_error);
}

TEST(CalculatorTest, PrintUndefinedVariable)
{
	Calculator calc;

	calc.Var("x");
	EXPECT_TRUE(std::isnan(calc.Print("x")));
}

// ============== Интеграционные тесты ==============

TEST(CalculatorTest, ComplexScenario)
{
	Calculator calc;

	// Создаем переменную через var
	calc.Var("x");
	EXPECT_TRUE(std::isnan(calc.Print("x")));

	// Присваиваем значение через let
	calc.Let("x", "10");
	EXPECT_DOUBLE_EQ(calc.Print("x"), 10.0);

	// Создаем новую переменную через let
	calc.Let("y", "20");
	EXPECT_DOUBLE_EQ(calc.Print("y"), 20.0);

	// Присваиваем значение из другой переменной
	calc.Let("z", "x");
	EXPECT_DOUBLE_EQ(calc.Print("z"), 10.0);

	// Изменяем исходную переменную
	calc.Let("x", "30");
	EXPECT_DOUBLE_EQ(calc.Print("x"), 30.0);
	EXPECT_DOUBLE_EQ(calc.Print("z"), 10.0); // z не изменилась
}