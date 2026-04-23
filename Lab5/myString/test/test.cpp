#include <gtest/gtest.h>
#include "../MyString.h"
#include "../MyStringOps.h"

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

TEST(Comparison, EqualOperator)
{
	MyString s1("Hello");
	MyString s2("Hello");
	MyString s3("World");

	EXPECT_TRUE(s1 == s2);
	EXPECT_TRUE(s1 == s1); // Сам с собой
	EXPECT_FALSE(s1 == s3);
}

TEST(Comparison, EqualWithEmbeddedNulls)
{
	const char* data1 = "A\0B\0C";
	const char* data2 = "A\0B\0C";
	const char* data3 = "A\0B\0D";

	MyString s1(data1, 5);
	MyString s2(data2, 5);
	MyString s3(data3, 5);

	EXPECT_TRUE(s1 == s2);
	EXPECT_FALSE(s1 == s3);
}

TEST(Comparison, NotEqualOperator)
{
	MyString s1("Hello");
	MyString s2("Hello");
	MyString s3("World");

	EXPECT_FALSE(s1 != s2);
	EXPECT_TRUE(s1 != s3);
}

TEST(Comparison, LessThan)
{
	MyString s1("Apple");
	MyString s2("Banana");
	MyString s3("Apple");

	EXPECT_TRUE(s1 < s2);
	EXPECT_FALSE(s2 < s1);
	EXPECT_FALSE(s1 < s3);
}

TEST(Comparison, LessThanWithDifferentLengths)
{
	MyString s1("Hello");
	MyString s2("HelloWorld");
	MyString s3("Hell");

	EXPECT_TRUE(s1 < s2);
	EXPECT_FALSE(s3 < s1); // "Hell" < "Hello" - true, потому что короче
	EXPECT_TRUE(s3 < s1);
}

TEST(Comparison, GreaterThan)
{
	MyString s1("Banana");
	MyString s2("Apple");

	EXPECT_TRUE(s1 > s2);
	EXPECT_FALSE(s2 > s1);
}

TEST(Comparison, LessOrEqual)
{
	MyString s1("Apple");
	MyString s2("Apple");
	MyString s3("Banana");

	EXPECT_TRUE(s1 <= s2);
	EXPECT_TRUE(s1 <= s3);
	EXPECT_FALSE(s3 <= s1);
}

TEST(Comparison, GreaterOrEqual)
{
	MyString s1("Banana");
	MyString s2("Banana");
	MyString s3("Apple");

	EXPECT_TRUE(s1 >= s2);
	EXPECT_TRUE(s1 >= s3);
	EXPECT_FALSE(s3 >= s1);
}

TEST(Comparison, CompareEmptyStrings)
{
	MyString s1;
	MyString s2;
	MyString s3("NonEmpty");

	EXPECT_TRUE(s1 == s2);
	EXPECT_TRUE(s1 <= s2);
	EXPECT_TRUE(s1 >= s2);
	EXPECT_TRUE(s1 < s3);
	EXPECT_TRUE(s3 > s1);
}

TEST(Comparison, LexicographicalOrder)
{
	MyString s1("abc");
	MyString s2("abd");
	MyString s3("ab");

	EXPECT_TRUE(s1 < s2);
	EXPECT_TRUE(s1 > s3);
	EXPECT_TRUE(s3 < s1);
}

TEST(Comparison, CaseSensitive)
{
	MyString s1("Hello");
	MyString s2("hello");

	EXPECT_TRUE(s1 < s2); // 'H' (72) < 'h' (104)
	EXPECT_FALSE(s1 == s2);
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

