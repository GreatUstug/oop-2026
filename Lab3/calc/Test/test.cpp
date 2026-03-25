#include "../Calculator.h"
#include <gtest/gtest.h>
#include <sstream>
#include <streambuf>

TEST(CalculatorTest, CreateVariable)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Var("x"));
}

TEST(CalculatorTest, CreateVariable_Duplicate)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Var("x"));
	EXPECT_THROW(calc.Var("x"), std::invalid_argument);
}

TEST(CalculatorTest, CreateVariable_InvalidName)
{
	Calculator calc;
	EXPECT_THROW(calc.Var(""), std::runtime_error);
	EXPECT_THROW(calc.Var("123"), std::runtime_error);
	EXPECT_THROW(calc.Var("x-y"), std::runtime_error);
}

TEST(CalculatorTest, LetWithNumber)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Let("x", "42.5"));
	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "x:42.50\n");
}

TEST(CalculatorTest, LetWithInteger)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Let("x", "100"));
	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "x:100.00\n");
}

TEST(CalculatorTest, LetWithNegativeNumber)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Let("x", "-15.75"));
	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "x:-15.75\n");
}

TEST(CalculatorTest, LetWithVariable)
{
	Calculator calc;
	calc.Let("x", "10");
	EXPECT_NO_THROW(calc.Let("y", "x"));
	testing::internal::CaptureStdout();
	calc.Print("y");
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "y:10.00\n");
}

TEST(CalculatorTest, LetWithVariableNotExists)
{
	Calculator calc;
	EXPECT_THROW(calc.Let("x", "y"), std::runtime_error);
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
	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string out1 = testing::internal::GetCapturedStdout();
	EXPECT_EQ(out1, "x:10.00\n");

	calc.Let("x", "20");
	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string out2 = testing::internal::GetCapturedStdout();
	EXPECT_EQ(out2, "x:20.00\n");
}

TEST(CalculatorTest, LetChainAssignment)
{
	Calculator calc;
	calc.Let("a", "5");
	calc.Let("b", "a");
	calc.Let("c", "b");

	testing::internal::CaptureStdout();
	calc.Print("a");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "a:5.00\n");

	testing::internal::CaptureStdout();
	calc.Print("b");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "b:5.00\n");

	testing::internal::CaptureStdout();
	calc.Print("c");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "c:5.00\n");
}

TEST(CalculatorTest, PrintVariable)
{
	Calculator calc;
	calc.Let("x", "42.5");
	testing::internal::CaptureStdout();
	calc.Print("x");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:42.50\n");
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
	testing::internal::CaptureStdout();
	calc.Print("x");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:nan\n");
}

TEST(CalculatorTest, FnSimpleAssignment)
{
	Calculator calc;
	calc.Let("x", "10");
	calc.Fn("f", "x");
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:10.00\n");
}

TEST(CalculatorTest, FnBinaryAddition)
{
	Calculator calc;
	calc.Let("x", "5");
	calc.Let("y", "3");
	calc.Fn("f", "x", "y", '+');
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:8.00\n");
}

TEST(CalculatorTest, FnDivisionByZero)
{
	Calculator calc;
	calc.Let("x", "10");
	calc.Let("y", "0");
	calc.Fn("f", "x", "y", '/');
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:nan\n");
}

TEST(CalculatorTest, FnUndefinedOperand)
{
	Calculator calc;
	calc.Var("x");
	calc.Fn("f", "x", "x", '+');
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:nan\n");
}

TEST(CalculatorTest, FnReevaluatesOnPrint)
{
	Calculator calc;
	calc.Let("x", "5");
	calc.Let("y", "3");
	calc.Fn("f", "x", "y", '*');
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:15.00\n");

	calc.Let("x", "10");
	testing::internal::CaptureStdout();
	calc.Print("f");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "f:30.00\n");
}

TEST(CalculatorTest, PrintVarsEmpty)
{
	Calculator calc;
	testing::internal::CaptureStdout();
	calc.PrintVars();
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "");
}

TEST(CalculatorTest, PrintVarsSorted)
{
	Calculator calc;
	calc.Let("z", "3");
	calc.Let("a", "1");
	calc.Let("m", "2");
	testing::internal::CaptureStdout();
	calc.PrintVars();
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "a:1.00\nm:2.00\nz:3.00\n");
}

TEST(CalculatorTest, PrintVarsWithUndefined)
{
	Calculator calc;
	calc.Var("x");
	calc.Let("y", "5");
	testing::internal::CaptureStdout();
	calc.PrintVars();
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:nan\ny:5.00\n");
}

TEST(CalculatorTest, PrintFnsEmpty)
{
	Calculator calc;
	testing::internal::CaptureStdout();
	calc.PrintFns();
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "");
}

TEST(CalculatorTest, PrintFnsSorted)
{
	Calculator calc;
	calc.Let("a", "1");
	calc.Let("b", "2");
	calc.Fn("z", "a");
	calc.Fn("a_fn", "b");
	testing::internal::CaptureStdout();
	calc.PrintFns();
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "a_fn:2.00\nz:1.00\n");
}

TEST(CalculatorTest, ComplexScenario)
{
	Calculator calc;
	calc.Var("x");
	testing::internal::CaptureStdout();
	calc.Print("x");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:nan\n");

	calc.Let("x", "10");
	testing::internal::CaptureStdout();
	calc.Print("x");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:10.00\n");

	calc.Let("y", "20");
	testing::internal::CaptureStdout();
	calc.Print("y");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "y:20.00\n");

	calc.Let("z", "x");
	testing::internal::CaptureStdout();
	calc.Print("z");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "z:10.00\n");

	calc.Let("x", "30");
	testing::internal::CaptureStdout();
	calc.Print("x");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "x:30.00\n");

	testing::internal::CaptureStdout();
	calc.Print("z");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "z:10.00\n");
}

TEST(CalculatorTest, FullWorkflow)
{
	Calculator calc;
	calc.Var("a");
	calc.Var("b");
	calc.Let("a", "10");
	calc.Let("b", "5");
	calc.Fn("sum", "a", "b", '+');
	calc.Fn("diff", "a", "b", '-');
	calc.Fn("prod", "a", "b", '*');
	calc.Fn("quot", "a", "b", '/');

	testing::internal::CaptureStdout();
	calc.Print("sum");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "sum:15.00\n");

	testing::internal::CaptureStdout();
	calc.Print("diff");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "diff:5.00\n");

	testing::internal::CaptureStdout();
	calc.Print("prod");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "prod:50.00\n");

	testing::internal::CaptureStdout();
	calc.Print("quot");
	EXPECT_EQ(testing::internal::GetCapturedStdout(), "quot:2.00\n");

	testing::internal::CaptureStdout();
	calc.PrintVars();
	std::string vars = testing::internal::GetCapturedStdout();
	EXPECT_NE(vars.find("a:10.00"), std::string::npos);
	EXPECT_NE(vars.find("b:5.00"), std::string::npos);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string fns = testing::internal::GetCapturedStdout();
	EXPECT_NE(fns.find("diff:5.00"), std::string::npos);
	EXPECT_NE(fns.find("sum:15.00"), std::string::npos);
}