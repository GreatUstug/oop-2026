#include <gtest/gtest.h>
#include "../../dictionary/dictionary.h"
#include "../../dictionary/args.h"
#include <sstream>
#include <fstream>
#include <windows.h>

std::string CreateTempFile(const std::string& content) {
    std::string filename = "test_dict_" + std::to_string(rand()) + ".txt";
    std::ofstream file(filename);
    file << content;
    file.close();
    return filename;
}

void DeleteTempFile(const std::string& filename) {
    std::remove(filename.c_str());
}

int main(int argc, char** argv) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// GetDictionaryFilename

TEST(GetDictionaryFilename, NoArguments) {
    char* argv[] = { (char*)"program.exe" };
    int argc = 1;

    std::string result = GetDictionaryFilename(argc, argv);
    EXPECT_EQ(result, "");
}

TEST(GetDictionaryFilename, WithFilename) {
    char* argv[] = { (char*)"program.exe", (char*)"dictionary.txt" };
    int argc = 2;

    std::string result = GetDictionaryFilename(argc, argv);
    EXPECT_EQ(result, "dictionary.txt");
}

TEST(GetDictionaryFilename, TooManyArguments) {
    char* argv[] = { (char*)"program.exe", (char*)"file1.txt", (char*)"file2.txt" };
    int argc = 3;

    EXPECT_THROW(GetDictionaryFilename(argc, argv), std::runtime_error);
}

// ProcessDictionary

TEST(ProcessDictionary, SimpleTranslation) {
    std::string filename = CreateTempFile("cat кот\ndog собака\n");

    std::istringstream input("cat\n...\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("кот") != std::string::npos);
}

TEST(ProcessDictionary, ReverseTranslation) {
    std::string filename = CreateTempFile("cat кот\ndog собака\n");

    std::istringstream input("кот\n...\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("cat") != std::string::npos);
}

TEST(ProcessDictionary, AddNewWord) {
    std::string filename = CreateTempFile("");

    std::istringstream input("cat\nкот\n...\nn\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("сохранено") != std::string::npos);
}

TEST(ProcessDictionary, AddNewWordAndSave) {
    std::string filename = CreateTempFile("");

    std::istringstream input("cat\nкот\n...\ny\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    std::ifstream file(filename);
    std::string line;
    std::getline(file, line);
    file.close();

    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("сохранены") != std::string::npos);
    EXPECT_EQ(line, "cat кот");
}

TEST(ProcessDictionary, EmptyInput) {
    std::string filename = CreateTempFile("");

    std::istringstream input("\n...\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("Введите слово") != std::string::npos);
}

TEST(ProcessDictionary, ExitImmediately) {
    std::string filename = CreateTempFile("");

    std::istringstream input("...\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("До свидания") != std::string::npos);
}

TEST(ProcessDictionary, CaseInsensitiveSearch) {
    std::string filename = CreateTempFile("cat кот\n");

    std::istringstream input("CAT\n...\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("кот") != std::string::npos);
}

TEST(ProcessDictionary, MultipleWords) {
    std::string filename = CreateTempFile("");

    std::istringstream input(
        "cat\nкот\n"
        "dog\nсобака\n"
        "...\n"
        "n\n"
    );
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("cat") != std::string::npos);
    EXPECT_TRUE(output.find("dog") != std::string::npos);
    EXPECT_TRUE(output.find("кот") != std::string::npos);
    EXPECT_TRUE(output.find("собака") != std::string::npos);
}

TEST(ProcessDictionary, UnknownWordSkip) {
    std::string filename = CreateTempFile("");

    std::istringstream input("cat\n\n...\nn\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);
    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("проигнорировано") != std::string::npos);
}

TEST(ProcessDictionary, EmptyFilename) {
    std::istringstream input("cat\nкот\n...\ny\n");
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary("");
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    EXPECT_TRUE(output.find("Имя файла не указано") != std::string::npos);
}

TEST(ProcessDictionary, NoSaveOnExit) {
    std::string filename = CreateTempFile("cat кот\n");

    std::istringstream input(
        "bird\n"
        "птица\n"
        "...\n"
        "n\n"
    );
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    std::ifstream file(filename);
    std::string line;
    std::getline(file, line);
    file.close();

    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("не сохранены") != std::string::npos);
    EXPECT_EQ(line, "cat кот");
}

TEST(ProcessDictionary, FullWorkflow) {
    std::string filename = CreateTempFile("cat кот\n");

    std::istringstream input(
        "cat\n"
        "...\n"
        "y\n"
    );
    auto oldCin = std::cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    ProcessDictionary(filename);
    std::string output = testing::internal::GetCapturedStdout();

    std::cin.rdbuf(oldCin);

    std::ifstream file(filename);
    std::string line1, line2;
    std::getline(file, line1);
    std::getline(file, line2);
    file.close();

    DeleteTempFile(filename);

    EXPECT_TRUE(output.find("кот") != std::string::npos);
}