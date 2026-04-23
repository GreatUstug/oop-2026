#include <gtest/gtest.h>
#include "../MyString.h"

TEST(CMyStringStep1, DefaultConstructorCreatesEmptyString) {
    MyString s;
    EXPECT_EQ(s.GetLength(), 0);
    EXPECT_STREQ(s.GetStringData(), "");
    EXPECT_GE(s.GetCapacity(), 1);
}

TEST(CMyStringStep1, ClearMakesStringEmpty) {
    MyString s;
    s.Clear();
    EXPECT_EQ(s.GetLength(), 0);
    EXPECT_STREQ(s.GetStringData(), "");
}

TEST(CMyStringStep1, SubStringFromEmptyReturnsEmpty) {
    MyString s;
    auto sub = s.SubString(0, 10);
    EXPECT_EQ(sub.GetLength(), 0);
}

// step2_test.cpp
TEST(CMyStringStep2, ConstructorFromCString)
{
	MyString s("Hello");
	EXPECT_EQ(s.GetLength(), 5);
	EXPECT_STREQ(s.GetStringData(), "Hello");
	EXPECT_EQ(s.GetCapacity(), 6);
}

TEST(CMyStringStep2, ConstructorFromEmptyCString)
{
	MyString s("");
	EXPECT_EQ(s.GetLength(), 0);
	EXPECT_STREQ(s.GetStringData(), "");
	EXPECT_EQ(s.GetCapacity(), 1);
}

TEST(CMyStringStep2, ConstructorFromNullptr)
{
	MyString s(nullptr);
	EXPECT_EQ(s.GetLength(), 0);
	EXPECT_STREQ(s.GetStringData(), "");
}

TEST(CMyStringStep2, ClearNonEmptyString)
{
	MyString s("Test");
	s.Clear();
	EXPECT_EQ(s.GetLength(), 0);
	EXPECT_STREQ(s.GetStringData(), "");
	EXPECT_GE(s.GetCapacity(), 5);
}

// step3_test.cpp
TEST(CMyStringStep3, ConstructorWithLengthHandlesEmbeddedNulls)
{
	const char* data = "AB\0CD\0EF";
	MyString s(data, 7); // A B \0 C D \0 E

	EXPECT_EQ(s.GetLength(), 7);
	EXPECT_EQ(s.GetStringData()[0], 'A');
	EXPECT_EQ(s.GetStringData()[1], 'B');
	EXPECT_EQ(s.GetStringData()[2], '\0');
	EXPECT_EQ(s.GetStringData()[3], 'C');
	EXPECT_EQ(s.GetStringData()[4], 'D');
	EXPECT_EQ(s.GetStringData()[5], '\0');
	EXPECT_EQ(s.GetStringData()[6], 'E');
	EXPECT_EQ(s.GetStringData()[7], '\0');
}

TEST(CMyStringStep3, ConstructorWithLengthZeroLength)
{
	MyString s("Any data", 0);
	EXPECT_EQ(s.GetLength(), 0);
	EXPECT_STREQ(s.GetStringData(), "");
}

TEST(CMyStringStep3, ConstructorWithLengthPartialCopy)
{
	MyString s("Hello World", 5);
	EXPECT_EQ(s.GetLength(), 5);
	EXPECT_STREQ(s.GetStringData(), "Hello");
}

TEST(CMyStringStep4, CopyConstructorDeepCopy)
{
	MyString original("Deep copy");
	MyString copy(original);

	EXPECT_EQ(copy.GetLength(), original.GetLength());
	EXPECT_STREQ(copy.GetStringData(), original.GetStringData());
	EXPECT_NE(copy.GetStringData(), original.GetStringData());
}

TEST(CMyStringStep4, CopyConstructorIndependentModification)
{
	MyString original("Original");
	MyString copy(original);

	original.Clear();

	EXPECT_EQ(original.GetLength(), 0);
	EXPECT_EQ(copy.GetLength(), 8);
	EXPECT_STREQ(copy.GetStringData(), "Original");
}

TEST(CMyStringStep4, CopyConstructorCopiesEmbeddedNulls)
{
	const char* data = "A\0B\0C";
	MyString original(data, 5);
	MyString copy(original);

	EXPECT_EQ(copy.GetLength(), 5);
	EXPECT_EQ(memcmp(copy.GetStringData(), data, 5), 0);
}

// step5_test.cpp
TEST(CMyStringStep5, MoveConstructorTransfersOwnership)
{
	MyString source("Moving data");
	const char* sourceDataPtr = source.GetStringData();
	size_t sourceLen = source.GetLength();

	MyString dest(std::move(source));

	EXPECT_EQ(dest.GetLength(), sourceLen);
	EXPECT_EQ(dest.GetStringData(), sourceDataPtr);
	EXPECT_EQ(source.GetLength(), 0);
	EXPECT_STREQ(source.GetStringData(), "");
	EXPECT_NE(source.GetStringData(), nullptr);
}

//TEST(CMyStringStep5, MoveConstructorSourceRemainsValid)
//{
//	MyString source("Valid after move");
//	MyString dest(std::move(source));
//
//	// source должен быть в валидном состоянии (пустая строка)
//	source.Clear(); // не должно крашнуться
//	EXPECT_EQ(source.GetLength(), 0);
//	EXPECT_STREQ(source.GetStringData(), "");
//
//	source = MyString("New data"); // можно присвоить новое значение
//	EXPECT_EQ(source.GetLength(), 9);
//}

TEST(CMyStringStep5, MoveConstructorEmptySource)
{
	MyString source;
	const char* emptyPtr = source.GetStringData();

	MyString dest(std::move(source));

	EXPECT_EQ(dest.GetLength(), 0);
	EXPECT_STREQ(dest.GetStringData(), "");
	EXPECT_EQ(source.GetLength(), 0);
	EXPECT_EQ(source.GetStringData(), emptyPtr);
}

TEST(MoveConstructor, TransfersOwnership)
{
	MyString source("Hello World");
	const char* originalPtr = source.GetStringData();
	size_t originalLen = source.GetLength();
	size_t originalCap = source.GetCapacity();

	MyString dest(std::move(source));

	// dest теперь владеет данными
	EXPECT_EQ(dest.GetLength(), originalLen);
	EXPECT_EQ(dest.GetCapacity(), originalCap);
	EXPECT_EQ(dest.GetStringData(), originalPtr);
	EXPECT_STREQ(dest.GetStringData(), "Hello World");

	// source теперь пустая, но валидная строка
	EXPECT_EQ(source.GetLength(), 0);
	EXPECT_EQ(source.GetCapacity(), 1);
	EXPECT_STREQ(source.GetStringData(), "");
	EXPECT_NE(source.GetStringData(), nullptr);
}

//TEST(MoveConstructor, SourceCanBeUsedAfterMove)
//{
//	MyString source("Move me");
//	MyString dest(std::move(source));
//
//	// source должен быть пустым, но работоспособным
//	EXPECT_EQ(source.GetLength(), 0);
//	source.Clear(); // Не должно крашнуться
//	EXPECT_EQ(source.GetLength(), 0);
//
//	// Можно создать новую строку в source
//	source = MyString("New string"); // Нужен будет operator=
//}

TEST(MoveConstructor, MoveEmptyString)
{
	MyString source;
	const char* sourcePtr = source.GetStringData();

	MyString dest(std::move(source));

	EXPECT_EQ(dest.GetLength(), 0);
	EXPECT_STREQ(dest.GetStringData(), "");
	EXPECT_EQ(source.GetLength(), 0);
	EXPECT_NE(source.GetStringData(), sourcePtr); // Указатели разные, т.к. выделена новая память
	EXPECT_STREQ(source.GetStringData(), "");
}

TEST(MoveConstructor, MoveStringWithNulls)
{
	const char* data = "A\0B\0C";
	MyString source(data, 5);
	const char* originalPtr = source.GetStringData();

	MyString dest(std::move(source));

	EXPECT_EQ(dest.GetLength(), 5);
	EXPECT_EQ(dest.GetStringData(), originalPtr);
	EXPECT_EQ(dest.GetStringData()[0], 'A');
	EXPECT_EQ(dest.GetStringData()[2], '\0');
	EXPECT_EQ(dest.GetStringData()[4], 'C');
}

TEST(MoveConstructor, MultipleMoves)
{
	MyString s1("First");
	MyString s2(std::move(s1));
	MyString s3(std::move(s2));

	EXPECT_EQ(s3.GetLength(), 5);
	EXPECT_STREQ(s3.GetStringData(), "First");

	EXPECT_EQ(s1.GetLength(), 0);
	EXPECT_EQ(s2.GetLength(), 0);
}

TEST(AssignmentOperator, CopyAssignment)
{
	MyString s1("Hello");
	MyString s2("World");
	s2 = s1;
	EXPECT_STREQ(s2.GetStringData(), "Hello");
	EXPECT_NE(s2.GetStringData(), s1.GetStringData()); // разные адреса
}

TEST(AssignmentOperator, SelfAssignment)
{
	MyString s1("Hello");
	s1 = s1; // Не должно крашнуться
	EXPECT_STREQ(s1.GetStringData(), "Hello");
}

TEST(IOOperators, OutputOperator)
{
	MyString s("Hello");
	std::stringstream ss;
	ss << s;
	EXPECT_EQ(ss.str(), "Hello");
}

TEST(IOOperators, InputOperator)
{
	MyString s;
	std::stringstream ss("TestInput");
	ss >> s;
	EXPECT_STREQ(s.GetStringData(), "TestInput");
}