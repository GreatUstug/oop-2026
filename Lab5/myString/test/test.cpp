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