#include <gtest/gtest.h>
#include "../MyString.h"

TEST(CMyStringStep1, DefaultConstructorCreatesEmptyString) {
    CMyString s;
    EXPECT_EQ(s.GetLength(), 0);
    EXPECT_STREQ(s.GetStringData(), "");
    EXPECT_GE(s.GetCapacity(), 1);
}

TEST(CMyStringStep1, ClearMakesStringEmpty) {
    CMyString s;
    s.Clear();
    EXPECT_EQ(s.GetLength(), 0);
    EXPECT_STREQ(s.GetStringData(), "");
}

TEST(CMyStringStep1, SubStringFromEmptyReturnsEmpty) {
    CMyString s;
    auto sub = s.SubString(0, 10);
    EXPECT_EQ(sub.GetLength(), 0);
}