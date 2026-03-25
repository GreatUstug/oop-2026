#include <gtest/gtest.h>
#include "../../vector/vector.h"
#include <sstream>
#include <limits>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// ProcessVector

TEST(ProcessVector, ValidInput) {
    std::istringstream input("2.0 3.0 4.0 -1.0");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "-4.000 -3.000 -2.000 1.000 \n");
}

TEST(ProcessVector, EmptyInput) {
    std::istringstream input("");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "\n");
}

TEST(ProcessVector, SingleNumber) {
    std::istringstream input("5.0");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "25.000 \n");
}

TEST(ProcessVector, WithZero) {
    std::istringstream input("5 0 3 1");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "0.000 0.000 0.000 0.000 \n");
}

TEST(ProcessVector, AllNegative) {
    std::istringstream input("-5 -2 -10 -1");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "10.000 20.000 50.000 100.000 \n");
}

TEST(ProcessVector, MixedPositiveNegative) {
    std::istringstream input("2.5 -1.5 3.0 -2.0");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "-6.000 -5.000 3.000 4.000 \n");
}

TEST(ProcessVector, MinValueIsOne) {
    std::istringstream input("1 2 3 4");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "1.000 2.000 3.000 4.000 \n");
}

TEST(ProcessVector, MinValueIsMinusOne) {
    std::istringstream input("-1 2 -3 4");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "-12.000 -6.000 3.000 9.000 \n");
}

TEST(ProcessVector, AllNumbersSame) {
    std::istringstream input("3.5 3.5 3.5");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "12.250 12.250 12.250 \n");
}

TEST(ProcessVector, ScientificNotation) {
    std::istringstream input("1e-3 2e-3 3e-3");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "0.000 0.000 0.000 \n");
}

TEST(ProcessVector, DecimalNumbers) {
    std::istringstream input("1.5 2.7 3.2");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "2.250 4.050 4.800 \n");
}

TEST(ProcessVector, MultipleSpaces) {
    std::istringstream input("1.5    2.0    3.7");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "2.250 3.000 5.550 \n");
}

TEST(ProcessVector, PrecisionTest) {
    std::istringstream input("1.012345 2.012345");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessVector();
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    EXPECT_EQ(output, "1.025 2.037 \n");
}

TEST(ProcessVector, InvalidInput) {
    std::istringstream input("2.0 abc 4.0");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessVector(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}

TEST(ProcessVector, OverflowInput) {
    float maxFloat = std::numeric_limits<float>::max();
    float largeButNotMax = maxFloat / 100.0f;
    std::istringstream input(std::to_string(largeButNotMax));
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    EXPECT_THROW(ProcessVector(), std::runtime_error);
    std::cin.rdbuf(oldCin);
}