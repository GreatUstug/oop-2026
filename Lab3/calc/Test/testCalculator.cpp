#include <gtest/gtest.h>
#include <iostream>
#include <sstream>
#include "../Calculator.h"
#include "../FunctionsTypes.h"
#include "../CalculatorCommandsHandler.h"


// var

TEST(VariableDeclarationTest, VarDeclaresNewVariable)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Var("x"));

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:nan\n");
}

TEST(VariableDeclarationTest, VarThrowsOnDuplicateIdentifier)
{
	Calculator calc;
	calc.Var("x");

	EXPECT_THROW(calc.Var("x"), std::invalid_argument);
}

TEST(VariableDeclarationTest, VarThrowsOnNameConflictWithFunction)
{
	Calculator calc;
	calc.Fn("f", "x");

	EXPECT_THROW(calc.Var("f"), std::invalid_argument);
}

TEST(VariableDeclarationTest, VarThrowsOnInvalidIdentifierStartingWithDigit)
{
	Calculator calc;
	EXPECT_THROW(calc.Var("1var"), std::runtime_error);
}

TEST(VariableDeclarationTest, VarThrowsOnInvalidIdentifierWithSpecialChars)
{
	Calculator calc;
	EXPECT_THROW(calc.Var("var@name"), std::runtime_error);
}

TEST(VariableDeclarationTest, VarThrowsOnEmptyIdentifier)
{
	Calculator calc;
	EXPECT_THROW(calc.Var(""), std::runtime_error);
}

TEST(VariableDeclarationTest, VarAllowsUnderscoreAndAlphanumeric)
{
	Calculator calc;
	EXPECT_NO_THROW(calc.Var("_var1"));
	EXPECT_NO_THROW(calc.Var("var_name_2"));
}

TEST(VariableAssignmentTest, LetAssignsNumericValueToExistingVariable)
{
	Calculator calc;
	calc.Var("x");

	EXPECT_NO_THROW(calc.Let("x", "42.5"));

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:42.50\n");
}

TEST(VariableAssignmentTest, LetCreatesVariableIfNotExists)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Let("x", "42.5"));

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:42.50\n");
}

TEST(VariableAssignmentTest, LetAssignsFromAnotherVariable)
{
	Calculator calc;
	calc.Let("x", "10");
	calc.Let("y", "x");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("y");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "y:10.00\n");
}

TEST(VariableAssignmentTest, LetThrowsWhenValueIsInvalid)
{
	Calculator calc;
	calc.Var("x");

	EXPECT_THROW(calc.Let("x", "abc"), std::runtime_error);
}

TEST(VariableAssignmentTest, LetThrowsWhenReferencingNonExistentVariable)
{
	Calculator calc;

	EXPECT_THROW(calc.Let("x", "nonexistent"), std::runtime_error);
}

TEST(VariableAssignmentTest, LetThrowsOnInvalidIdentifier)
{
	Calculator calc;
	EXPECT_THROW(calc.Let("1x", "10"), std::runtime_error);
}

TEST(FunctionDefinitionTest, FnDefinesUnaryFunction)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Fn("f", "x"));

	calc.Let("x", "5");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "f:5.00\n");
}

TEST(FunctionDefinitionTest, FnDefinesBinaryFunction)
{
	Calculator calc;

	EXPECT_NO_THROW(calc.Fn("add", "a", "b", operators::ADD));

	calc.Let("a", "10");
	calc.Let("b", "20");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "add:30.00\n");
}

TEST(FunctionDefinitionTest, FnThrowsOnDuplicateIdentifier)
{
	Calculator calc;
	calc.Fn("f", "x");

	EXPECT_THROW(calc.Fn("f", "x"), std::invalid_argument);
}

TEST(FunctionDefinitionTest, FnThrowsOnNameConflictWithVariable)
{
	Calculator calc;
	calc.Var("x");

	EXPECT_THROW(calc.Fn("x", "y"), std::invalid_argument);
}

TEST(FunctionDefinitionTest, FnThrowsOnInvalidIdentifier)
{
	Calculator calc;
	EXPECT_THROW(calc.Fn("1f", "x"), std::runtime_error);
}

TEST(FunctionEvaluationTest, EvaluateSimpleUnaryFunction)
{
	Calculator calc;
	calc.Fn("f", "x");
	calc.Let("x", "42");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "f:42.00\n");
}

TEST(FunctionEvaluationTest, EvaluateBinaryAdditionFunction)
{
	Calculator calc;
	calc.Fn("add", "a", "b", operators::ADD);
	calc.Let("a", "15");
	calc.Let("b", "25");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "add:40.00\n");
}

TEST(FunctionEvaluationTest, EvaluateBinarySubtractionFunction)
{
	Calculator calc;
	calc.Fn("sub", "a", "b", operators::SUB);
	calc.Let("a", "100");
	calc.Let("b", "30");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "sub:70.00\n");
}

TEST(FunctionEvaluationTest, EvaluateBinaryMultiplicationFunction)
{
	Calculator calc;
	calc.Fn("mul", "a", "b", operators::MUL);
	calc.Let("a", "12");
	calc.Let("b", "8");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "mul:96.00\n");
}

TEST(FunctionEvaluationTest, EvaluateBinaryDivisionFunction)
{
	Calculator calc;
	calc.Fn("div", "a", "b", operators::DIV);
	calc.Let("a", "100");
	calc.Let("b", "4");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "div:25.00\n");
}

TEST(FunctionEvaluationTest, DivisionByZeroReturnsNan)
{
	Calculator calc;
	calc.Fn("div", "a", "b", operators::DIV);
	calc.Let("a", "100");
	calc.Let("b", "0");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "div:nan\n");
}

TEST(FunctionEvaluationTest, EvaluateChainedFunctions)
{
	Calculator calc;
	calc.Fn("add", "a", "b", operators::ADD);
	calc.Fn("mul", "x", "y", operators::MUL);
	calc.Fn("composed", "add", "mul", operators::ADD);

	calc.Let("a", "10");
	calc.Let("b", "5");
	calc.Let("x", "3");
	calc.Let("y", "4");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("add:15.00"), std::string::npos);
	EXPECT_NE(output.find("mul:12.00"), std::string::npos);
	EXPECT_NE(output.find("composed:27.00"), std::string::npos);
}

TEST(PrintTest, PrintVariableExists)
{
	Calculator calc;
	calc.Let("x", "123.456");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:123.46\n");
}

TEST(PrintTest, PrintVariableNotExistsThrows)
{
	Calculator calc;

	EXPECT_THROW(calc.Print("nonexistent"), std::runtime_error);
}

TEST(PrintTest, PrintVarsPrintsAllVariables)
{
	Calculator calc;
	calc.Let("x", "10");
	calc.Let("y", "20.5");
	calc.Var("z");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintVars();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("x:10.00"), std::string::npos);
	EXPECT_NE(output.find("y:20.50"), std::string::npos);
	EXPECT_NE(output.find("z:nan"), std::string::npos);
}

TEST(PrintTest, PrintFnsPrintsAllFunctions)
{
	Calculator calc;
	calc.Fn("f1", "x");
	calc.Fn("add", "a", "b", operators::ADD);
	calc.Let("x", "5");
	calc.Let("a", "10");
	calc.Let("b", "15");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("f1:5.00"), std::string::npos);
	EXPECT_NE(output.find("add:25.00"), std::string::npos);
}

TEST(CacheTest, ClearCacheAfterVariableUpdate)
{
	Calculator calc;
	calc.Fn("f", "x");
	calc.Let("x", "10");
	calc.PrintFns();

	calc.Let("x", "20");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "f:20.00\n");
}

TEST(EdgeCasesTest, HandleNanValues)
{
	Calculator calc;
	calc.Var("x");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:nan\n");
}

TEST(EdgeCasesTest, FunctionWithNanOperandReturnsNan)
{
	Calculator calc;
	calc.Fn("add", "a", "b", operators::ADD);
	calc.Var("a");
	calc.Let("b", "10");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "add:nan\n");
}

TEST(EdgeCasesTest, LargeNumbersHandling)
{
	Calculator calc;
	calc.Let("x", "1e308");
	calc.Let("y", "1e308");
	calc.Fn("add", "x", "y", operators::ADD);

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("inf"), std::string::npos);
}

TEST(EdgeCasesTest, NegativeNumbers)
{
	Calculator calc;
	calc.Let("x", "-42.5");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:-42.50\n");
}

TEST(EdgeCasesTest, ZeroValues)
{
	Calculator calc;
	calc.Let("x", "0");

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.Print("x");
	std::cout.rdbuf(old);

	EXPECT_EQ(buffer.str(), "x:0.00\n");
}

TEST(ComplexScenarioTest, VariableReassignment)
{
	Calculator calc;
	calc.Let("x", "10");
	calc.Fn("f", "x");

	std::stringstream buffer1;
	std::streambuf* old = std::cout.rdbuf(buffer1.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);
	EXPECT_EQ(buffer1.str(), "f:10.00\n");

	calc.Let("x", "25");

	std::stringstream buffer2;
	old = std::cout.rdbuf(buffer2.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);
	EXPECT_EQ(buffer2.str(), "f:25.00\n");
}

TEST(ComplexScenarioTest, MultipleDependentFunctions)
{
	Calculator calc;

	calc.Let("a", "2");
	calc.Let("b", "3");
	calc.Let("c", "4");

	calc.Fn("ab", "a", "b", operators::ADD);
	calc.Fn("bc", "b", "c", operators::MUL);
	calc.Fn("abc", "ab", "bc", operators::ADD);

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("ab:5.00"), std::string::npos);
	EXPECT_NE(output.find("bc:12.00"), std::string::npos);
	EXPECT_NE(output.find("abc:17.00"), std::string::npos);
}

TEST(Example5Test, FibonacciSequenceCalculationWithLargeNumber)
{
	Calculator calc;

	calc.Let("v0", "0");
	calc.Let("v1", "1");

	calc.Fn("fib0", "v0");
	calc.Fn("fib1", "v1");

	calc.Fn("fib2", "fib1", "fib0", operators::ADD);
	calc.Fn("fib3", "fib2", "fib1", operators::ADD);
	calc.Fn("fib4", "fib3", "fib2", operators::ADD);
	calc.Fn("fib5", "fib4", "fib3", operators::ADD);
	calc.Fn("fib6", "fib5", "fib4", operators::ADD);
	calc.Fn("fib7", "fib6", "fib5", operators::ADD);
	calc.Fn("fib8", "fib7", "fib6", operators::ADD);
	calc.Fn("fib9", "fib8", "fib7", operators::ADD);
	calc.Fn("fib10", "fib9", "fib8", operators::ADD);
	calc.Fn("fib11", "fib10", "fib9", operators::ADD);
	calc.Fn("fib12", "fib11", "fib10", operators::ADD);
	calc.Fn("fib13", "fib12", "fib11", operators::ADD);
	calc.Fn("fib14", "fib13", "fib12", operators::ADD);
	calc.Fn("fib15", "fib14", "fib13", operators::ADD);
	calc.Fn("fib16", "fib15", "fib14", operators::ADD);
	calc.Fn("fib17", "fib16", "fib15", operators::ADD);
	calc.Fn("fib18", "fib17", "fib16", operators::ADD);
	calc.Fn("fib19", "fib18", "fib17", operators::ADD);
	calc.Fn("fib20", "fib19", "fib18", operators::ADD);
	calc.Fn("fib21", "fib20", "fib19", operators::ADD);
	calc.Fn("fib22", "fib21", "fib20", operators::ADD);
	calc.Fn("fib23", "fib22", "fib21", operators::ADD);
	calc.Fn("fib24", "fib23", "fib22", operators::ADD);
	calc.Fn("fib25", "fib24", "fib23", operators::ADD);
	calc.Fn("fib26", "fib25", "fib24", operators::ADD);
	calc.Fn("fib27", "fib26", "fib25", operators::ADD);
	calc.Fn("fib28", "fib27", "fib26", operators::ADD);
	calc.Fn("fib29", "fib28", "fib27", operators::ADD);
	calc.Fn("fib30", "fib29", "fib28", operators::ADD);
	calc.Fn("fib31", "fib30", "fib29", operators::ADD);
	calc.Fn("fib32", "fib31", "fib30", operators::ADD);
	calc.Fn("fib33", "fib32", "fib31", operators::ADD);
	calc.Fn("fib34", "fib33", "fib32", operators::ADD);
	calc.Fn("fib35", "fib34", "fib33", operators::ADD);
	calc.Fn("fib36", "fib35", "fib34", operators::ADD);
	calc.Fn("fib37", "fib36", "fib35", operators::ADD);
	calc.Fn("fib38", "fib37", "fib36", operators::ADD);
	calc.Fn("fib39", "fib38", "fib37", operators::ADD);
	calc.Fn("fib40", "fib39", "fib38", operators::ADD);
	calc.Fn("fib41", "fib40", "fib39", operators::ADD);
	calc.Fn("fib42", "fib41", "fib40", operators::ADD);
	calc.Fn("fib43", "fib42", "fib41", operators::ADD);
	calc.Fn("fib44", "fib43", "fib42", operators::ADD);
	calc.Fn("fib45", "fib44", "fib43", operators::ADD);
	calc.Fn("fib46", "fib45", "fib44", operators::ADD);
	calc.Fn("fib47", "fib46", "fib45", operators::ADD);
	calc.Fn("fib48", "fib47", "fib46", operators::ADD);
	calc.Fn("fib49", "fib48", "fib47", operators::ADD);
	calc.Fn("fib50", "fib49", "fib48", operators::ADD);

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	std::string output = buffer.str();
	EXPECT_NE(output.find("fib50:12586269025.00"), std::string::npos);

	buffer.str("");
	calc.Let("v0", "1");

	old = std::cout.rdbuf(buffer.rdbuf());
	calc.PrintFns();
	std::cout.rdbuf(old);

	output = buffer.str();
	EXPECT_NE(output.find("fib50:20365011074.00"), std::string::npos);
}

TEST(LargeChainTest, CacheWorksWithLargeChain)
{
	Calculator calc;

	calc.Let("x", "1");
	calc.Fn("f1", "x");

	const int CHAIN_SIZE = 1000000;

	for (int i = 2; i <= CHAIN_SIZE; ++i)
	{
		std::string current = "f" + std::to_string(i);
		std::string previous = "f" + std::to_string(i - 1);
		calc.Fn(current, previous, "x", operators::ADD);
	}

	std::stringstream buffer;
	std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());

	calc.PrintFns();

	std::cout.rdbuf(old);
	std::string output = buffer.str();
	EXPECT_NE(output.find(("f" + std::to_string(CHAIN_SIZE) + ":" + std::to_string(CHAIN_SIZE) + ".00")), std::string::npos);

	buffer.str("");
	old = std::cout.rdbuf(buffer.rdbuf());

	calc.PrintFns();

	std::cout.rdbuf(old);
	output = buffer.str();
	EXPECT_NE(output.find(("f" + std::to_string(CHAIN_SIZE) + ":" + std::to_string(CHAIN_SIZE) + ".00")), std::string::npos);

	buffer.str("");
	old = std::cout.rdbuf(buffer.rdbuf());

	calc.Let("x", "3");
	calc.PrintFns();

	std::cout.rdbuf(old);
	output = buffer.str();
	EXPECT_NE(output.find(("f" + std::to_string(CHAIN_SIZE) + ":" + std::to_string(CHAIN_SIZE * 3) + ".00")), std::string::npos);
}

TEST(IntegrationTest, ComplexExpressionWithMultipleDependencies)
{
	Calculator calc;

	calc.Let("a", "2");
	calc.Let("b", "3");
	calc.Let("c", "4");

	calc.Fn("ab", "a", "b", operators::ADD);
	calc.Fn("bc", "b", "c", operators::MUL);
	calc.Fn("abc", "ab", "bc", operators::ADD);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_NE(output.find("ab:5.00"), std::string::npos);
	EXPECT_NE(output.find("bc:12.00"), std::string::npos);
	EXPECT_NE(output.find("abc:17.00"), std::string::npos);
}

TEST(IntegrationTest, FibonacciLikeSequence)
{
	Calculator calc;

	calc.Let("v0", "0");
	calc.Let("v1", "1");

	calc.Fn("fib0", "v0");
	calc.Fn("fib1", "v1");
	calc.Fn("fib2", "fib1", "fib0", operators::ADD);
	calc.Fn("fib3", "fib2", "fib1", operators::ADD);
	calc.Fn("fib4", "fib3", "fib2", operators::ADD);
	calc.Fn("fib5", "fib4", "fib3", operators::ADD);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_NE(output.find("fib0:0.00"), std::string::npos);
	EXPECT_NE(output.find("fib1:1.00"), std::string::npos);
	EXPECT_NE(output.find("fib2:1.00"), std::string::npos);
	EXPECT_NE(output.find("fib3:2.00"), std::string::npos);
	EXPECT_NE(output.find("fib4:3.00"), std::string::npos);
	EXPECT_NE(output.find("fib5:5.00"), std::string::npos);
}

TEST(IntegrationTest, VariableReassignmentUpdatesFunctions)
{
	Calculator calc;

	calc.Let("x", "10");
	calc.Fn("f", "x");

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "f:10.00\n");

	calc.Let("x", "25");

	testing::internal::CaptureStdout();
	calc.PrintFns();
	output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "f:25.00\n");
}

TEST(IntegrationTest, DivisionByZeroReturnsNan)
{
	Calculator calc;

	calc.Let("a", "100");
	calc.Let("b", "0");
	calc.Fn("div", "a", "b", operators::DIV);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_EQ(output, "div:nan\n");
}

TEST(IntegrationTest, NanPropagationThroughFunctions)
{
	Calculator calc;

	calc.Var("a");
	calc.Let("b", "10");
	calc.Fn("add", "a", "b", operators::ADD);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_EQ(output, "add:nan\n");
}

TEST(IntegrationTest, CacheInvalidationOnVariableChange)
{
	Calculator calc;

	calc.Fn("f", "x");
	calc.Let("x", "10");

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "f:10.00\n");

	calc.Let("x", "20");

	testing::internal::CaptureStdout();
	calc.PrintFns();
	output = testing::internal::GetCapturedStdout();
	EXPECT_EQ(output, "f:20.00\n");
}

TEST(IntegrationTest, DeepFunctionChain)
{
	Calculator calc;

	calc.Let("x", "1");
	calc.Fn("f1", "x");

	for (int i = 2; i <= 10; ++i)
	{
		std::string current = "f" + std::to_string(i);
		std::string previous = "f" + std::to_string(i - 1);
		calc.Fn(current, previous, "x", operators::ADD);
	}

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_NE(output.find("f10:10.00"), std::string::npos);
}

TEST(IntegrationTest, NegativeNumbers)
{
	Calculator calc;

	calc.Let("x", "-42.5");

	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_EQ(output, "x:-42.50\n");
}

TEST(IntegrationTest, ZeroValues)
{
	Calculator calc;

	calc.Let("x", "0");

	testing::internal::CaptureStdout();
	calc.Print("x");
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_EQ(output, "x:0.00\n");
}

TEST(IntegrationTest, LargeNumbers)
{
	Calculator calc;

	calc.Let("x", "1e100");
	calc.Fn("f", "x");

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_FALSE(output.empty());
}

TEST(IntegrationTest, MixedOperations)
{
	Calculator calc;

	calc.Let("a", "10");
	calc.Let("b", "5");
	calc.Let("c", "2");

	calc.Fn("add", "a", "b", operators::ADD);
	calc.Fn("sub", "a", "b", operators::SUB);
	calc.Fn("mul", "add", "c", operators::MUL);
	calc.Fn("div", "sub", "c", operators::DIV);

	testing::internal::CaptureStdout();
	calc.PrintFns();
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_NE(output.find("add:15.00"), std::string::npos);
	EXPECT_NE(output.find("sub:5.00"), std::string::npos);
	EXPECT_NE(output.find("mul:30.00"), std::string::npos);
	EXPECT_NE(output.find("div:2.50"), std::string::npos);
}

TEST(IntegrationTest, PrintNonExistentVariable)
{
	Calculator calc;

	testing::internal::CaptureStdout();
	EXPECT_THROW(calc.Print("nonexistent"), std::runtime_error);
	testing::internal::GetCapturedStdout();
}

TEST(IntegrationTest, LetWithNonExistentVariableReference)
{
	Calculator calc;

	testing::internal::CaptureStdout();
	EXPECT_THROW(calc.Let("x", "nonexistent"), std::runtime_error);
	testing::internal::GetCapturedStdout();
}

TEST(IntegrationTest, VarWithExistingIdentifier)
{
	Calculator calc;
	calc.Var("x");

	testing::internal::CaptureStdout();
	EXPECT_THROW(calc.Var("x"), std::invalid_argument);
	testing::internal::GetCapturedStdout();
}

TEST(IntegrationTest, FnWithExistingIdentifier)
{
	Calculator calc;
	calc.Fn("f", "x");

	testing::internal::CaptureStdout();
	EXPECT_THROW(calc.Fn("f", "x"), std::invalid_argument);
	testing::internal::GetCapturedStdout();
}