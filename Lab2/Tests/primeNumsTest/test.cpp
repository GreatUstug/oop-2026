#include <gtest/gtest.h>
#include "../../primeNums/primeNums.h"
#include "../../primeNums/args.h"
#include <sstream>
#include <set>
#include <string>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// GetUpperbound

TEST(GetUpperbound, NoArguments) {
    char* argv[] = { (char*)"program.exe" };
    int argc = 1;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}

TEST(GetUpperbound, TooManyArguments) {
    char* argv[] = { (char*)"program.exe", (char*)"100", (char*)"extra" };
    int argc = 3;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}

TEST(GetUpperbound, ValidArgument) {
    char* argv[] = { (char*)"program.exe", (char*)"100" };
    int argc = 2;

    int result = GetUpperbound(argc, argv);
    EXPECT_EQ(result, 100);
}

TEST(GetUpperbound, ZeroArgument) {
    char* argv[] = { (char*)"program.exe", (char*)"0" };
    int argc = 2;

    int result = GetUpperbound(argc, argv);
    EXPECT_EQ(result, 0);
}

TEST(GetUpperbound, MaxBoundary) {
    char* argv[] = { (char*)"program.exe", (char*)"100000000" };
    int argc = 2;

    int result = GetUpperbound(argc, argv);
    EXPECT_EQ(result, 100000000);
}

TEST(GetUpperbound, UnderflowArgument) {
    char* argv[] = { (char*)"program.exe", (char*)"-10" };
    int argc = 2;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}

TEST(GetUpperbound, AboveMaxBoundary) {
    char* argv[] = { (char*)"program.exe", (char*)"100000001" };
    int argc = 2;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}

TEST(GetUpperbound, InvalidStringArgument) {
    char* argv[] = { (char*)"program.exe", (char*)"abc" };
    int argc = 2;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}

// ProcessEratosphenSieve 

TEST(ProcessEratosphenSieve, ValidInput) {
    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(30);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "2 3 5 7 11 13 17 19 23 29 \n");
}

TEST(ProcessEratosphenSieve, ValidInputZero) {
    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(0);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "\n");
}

TEST(ProcessEratosphenSieve, ValidInputOne) {
    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(1);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "\n");
}

TEST(ProcessEratosphenSieve, ValidInputTwo) {
    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(2);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "2 \n");
}

TEST(ProcessEratosphenSieve, LargeValidInput) {
    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(100000000);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_FALSE(output.empty());
    EXPECT_GT(output.size(), 5761455);
}

TEST(IntegrationTest, FullProgramFlow) {
    char* argv[] = { (char*)"program.exe", (char*)"30" };
    int argc = 2;

    int upperBound = GetUpperbound(argc, argv);
    EXPECT_EQ(upperBound, 30);

    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(upperBound);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "2 3 5 7 11 13 17 19 23 29 \n");
}

TEST(IntegrationTest, FullProgramFlowZero) {
    char* argv[] = { (char*)"program.exe", (char*)"0" };
    int argc = 2;

    int upperBound = GetUpperbound(argc, argv);
    EXPECT_EQ(upperBound, 0);

    testing::internal::CaptureStdout();
    ProcessEratosphenSieve(upperBound);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "\n");
}

TEST(IntegrationTest, FullProgramFlowInvalidArgument) {
    char* argv[] = { (char*)"program.exe", (char*)"-10" };
    int argc = 2;

    EXPECT_THROW({
        GetUpperbound(argc, argv);
        }, std::runtime_error);
}