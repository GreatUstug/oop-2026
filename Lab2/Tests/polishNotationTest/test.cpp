#include <gtest/gtest.h>
#include "../../polish/polish.h"
#include <sstream>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// ProcessPolishNotation

TEST(ProcessPolishNotation, SimpleAddition) {
    std::istringstream input("(+ 1 2)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("3") != std::string::npos);
}

TEST(ProcessPolishNotation, SimpleMultiplication) {
    std::istringstream input("(* 3 4)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("12") != std::string::npos);
}

TEST(ProcessPolishNotation, MultipleArguments) {
    std::istringstream input("(+ 1 2 3 4 5)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("15") != std::string::npos);
}

TEST(ProcessPolishNotation, NestedExpressions) {
    std::istringstream input("(* (+ 1 2) (+ 3 4))\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("21") != std::string::npos);
}

TEST(ProcessPolishNotation, DeeplyNested) {
    std::istringstream input("(* (+ 1 (* 2 3)) (+ 4 5))\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("63") != std::string::npos);
}

TEST(ProcessPolishNotation, NegativeNumbers) {
    std::istringstream input("(+ -5 3)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("-2") != std::string::npos);
}

TEST(ProcessPolishNotation, MultipleNegativeNumbers) {
    std::istringstream input("(* -2 -3 -4)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("-24") != std::string::npos);
}

TEST(ProcessPolishNotation, ExitCommand) {
    std::istringstream input("-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("Input your expression or -e for exit") != std::string::npos);
}

TEST(ProcessPolishNotation, MultipleExpressions) {
    std::istringstream input("(+ 1 2)\n(* 3 4)\n(+ 5 6 7)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    EXPECT_TRUE(output.find("3") != std::string::npos);
    EXPECT_TRUE(output.find("12") != std::string::npos);
    EXPECT_TRUE(output.find("18") != std::string::npos);
}

TEST(ProcessPolishNotation, MixedSpacesAndTabs) {
    std::istringstream input("(\t+\t1\t2\t)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessPolishNotation();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_TRUE(output.find("3") != std::string::npos);
}

TEST(ProcessPolishNotation, EmptyLine) {
    std::istringstream input("\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, MissingOperation) {
    std::istringstream input("( 1 2)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, InvalidOperation) {
    std::istringstream input("(- 1 2)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, UnexpectedCloseBracket) {
    std::istringstream input("(+ 1 2))\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, UnclosedBrackets) {
    std::istringstream input("(+ 1 2\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, NoArguments) {
    std::istringstream input("(+)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, NumberOutsideExpression) {
    std::istringstream input("42\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}
//- 5 тест
TEST(ProcessPolishNotation, InvalidCharacter) {
    std::istringstream input("(+ 1 2 e)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessPolishNotation, InvalidNumber) {
    std::istringstream input("(+ 1 abc)\n-e\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessPolishNotation(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}