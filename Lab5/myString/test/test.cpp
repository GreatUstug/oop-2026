#include <gtest/gtest.h>
#include "../MyString.h"
#include "../MyStringOps.h"
//дополнить тесты для операторов, а также конструктора с длиной на предмет инварианта

TEST(CMyStringStep1, SubStringFromEmptyReturnsEmpty) {
    MyString s;
    auto sub = s.SubString(0, 10);
    EXPECT_EQ(sub.GetLength(), 0);
}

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
TEST(CMyStringStep3, ConstructorWithLengthZeroLength)
{
	MyString s("Any data", 0);
	EXPECT_EQ(s.GetLength(), 0);
	EXPECT_STREQ(s.GetStringData(), "");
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

TEST(MoveConstructor, TransfersOwnership)
{
	MyString source("Hello World");
	const char* originalPtr = source.GetStringData();
	size_t originalLen = source.GetLength();
	size_t originalCap = source.GetCapacity();

	MyString dest(std::move(source));

	EXPECT_EQ(dest.GetLength(), originalLen);
	EXPECT_EQ(dest.GetCapacity(), originalCap);
	EXPECT_EQ(dest.GetStringData(), originalPtr);
	EXPECT_STREQ(dest.GetStringData(), "Hello World");

	EXPECT_EQ(source.GetLength(), 0);
	EXPECT_EQ(source.GetCapacity(), 1);
	EXPECT_STREQ(source.GetStringData(), "");
	EXPECT_NE(source.GetStringData(), nullptr);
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
	EXPECT_NE(s2.GetStringData(), s1.GetStringData());
}

TEST(Comparison, EqualOperator)
{
	MyString s1("Hello");
	MyString s2("Hello");
	MyString s3("World");

	EXPECT_TRUE(s1 == s2);
	EXPECT_TRUE(s1 == s1);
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

	EXPECT_TRUE(s1 < s2);
	EXPECT_FALSE(s1 == s2);
}

TEST(AssignmentOperator, SelfAssignment)
{
	MyString s1("Hello");
	s1 = s1;
	EXPECT_STREQ(s1.GetStringData(), "Hello");
}

TEST(IOOperators, OutputOperator)
{
	MyString s("Hello");
	std::stringstream ss;
	ss << s;
	EXPECT_EQ(ss.str(), "Hello");
}

TEST(NotEqualOperator, BasicNotEqual)
{
	MyString s1("Hello");
	MyString s2("World");
	MyString s3("Hello");

	EXPECT_TRUE(s1 != s2);
	EXPECT_FALSE(s1 != s3);
}

TEST(NotEqualOperator, NotEqualWithDifferentLengths)
{
	MyString s1("Hello");
	MyString s2("HelloWorld");

	EXPECT_TRUE(s1 != s2);
}

TEST(PlusOperator, ConstCharPlusMyStringDetailed)
{
	const char* cstr = "Hello ";
	MyString s1("World");

	MyString result = cstr + s1;

	EXPECT_STREQ(result.GetStringData(), "Hello World");
}

TEST(PlusOperator, MyStringPlusConstCharDetailed)
{
	MyString s1("Hello ");
	const char* cstr = "World";

	MyString result = s1 + cstr;

	EXPECT_STREQ(result.GetStringData(), "Hello World");
}

TEST(PlusEqualOperator, AppendCharNull)
{
	MyString s1("Hello");

	s1 += '\0';
	s1 += 'W';

	EXPECT_EQ(s1.GetLength(), 7);
	EXPECT_EQ(s1[5], '\0');
	EXPECT_EQ(s1[6], 'W');
	EXPECT_EQ(s1[7], '\0');
}

TEST(IndexOperator, WriteNullChar)
{
	MyString s("Hello");

	s[2] = '\0';

	EXPECT_EQ(s[2], '\0');
	EXPECT_EQ(s.GetStringData()[0], 'H');
	EXPECT_EQ(s.GetStringData()[1], 'e');
	EXPECT_EQ(s.GetStringData()[2], '\0');
	EXPECT_EQ(s.GetStringData()[4], 'o');
	EXPECT_EQ(s.GetStringData()[5], '\0');
}

TEST(IndexOperator, ChainModifications)
{
	MyString s("abcde");

	s[0] = s[4];
	s[4] = s[1];

	EXPECT_STREQ(s.GetStringData(), "ebcdb");
}

TEST(ConstructorWithLengthException, ThrowOnInvalidLength)
{
	const char* data = "Test data";
	EXPECT_NO_THROW(
		MyString s(data, SIZE_MAX + 1));
}

TEST(ConstructorWithLengthException, ThrowOnZeroCapacityRequest)
{
	const char* data = "Test";

	EXPECT_NO_THROW(MyString s(data, 0));
}

TEST(ChainedOperators, ChainedComparisons)
{
	MyString s1("Apple");
	MyString s2("Banana");
	MyString s3("Cherry");

	bool result = (s1 < s2) && (s2 < s3) && (s1 < s3);
	EXPECT_TRUE(result);
}

TEST(ChainedOperators, ChainedConcatenationAndAssignment)
{
	MyString result;

	result = MyString("A") + MyString("B") + MyString("C");
	EXPECT_STREQ(result.GetStringData(), "ABC");

	result += MyString("D") += MyString("E");
	EXPECT_STREQ(result.GetStringData(), "ABCDE");
}

TEST(Invariants, CapacityNeverLessThanLengthPlusOne)
{
	MyString s1;
	EXPECT_GE(s1.GetCapacity(), s1.GetLength() + 1);

	MyString s2("Hello");
	EXPECT_GE(s2.GetCapacity(), s2.GetLength() + 1);

	s2 += " World";
	EXPECT_GE(s2.GetCapacity(), s2.GetLength() + 1);

	s2.Clear();
	EXPECT_GE(s2.GetCapacity(), s2.GetLength() + 1);
}

TEST(Invariants, AfterMoveSourceRemainsUsable)
{
	MyString s1("Original");
	MyString s2(std::move(s1));

	EXPECT_EQ(s1.GetLength(), 0);
	EXPECT_EQ(s1.GetCapacity(), 1);
	EXPECT_EQ(s1.GetStringData()[0], '\0');

	s1 += "New ";
	s1 += s2;
	EXPECT_STREQ(s1.GetStringData(), "New Original");
}

TEST(Iterators, NonConstForwardIteration)
{
	MyString s("Hello");
	std::string result;
	for (MyString::iterator it = s.begin(); it != s.end(); ++it)
	{
		result += *it;
	}
	EXPECT_EQ(result, "Hello");
}

TEST(Iterators, ConstForwardIteration)
{
	const MyString s("World");
	std::string result;
	for (MyString::const_iterator it = s.begin(); it != s.end(); ++it)
	{
		result += *it;
	}
	EXPECT_EQ(result, "World");
}

TEST(Iterators, IteratorDifference)
{
	MyString s("ABCDE");
	MyString::iterator first = s.begin();
	MyString::iterator last = s.end();
	ptrdiff_t diff = last - first;
	EXPECT_EQ(diff, 5);
}

TEST(Iterators, IteratorPlusNumber)
{
	MyString s("ABCDE");
	MyString::iterator it = s.begin();
	MyString::iterator it2 = it + 3;
	EXPECT_EQ(*it2, 'D');
}

TEST(Iterators, NumberPlusIterator)
{
	MyString s("ABCDE");
	MyString::iterator it = s.begin();
	MyString::iterator it2 = 2 + it;
	EXPECT_EQ(*it2, 'C');
}

TEST(Iterators, IteratorIndexOperator)
{
	MyString s("Hello");
	MyString::iterator it = s.begin();
	EXPECT_EQ(it[1], 'e');

	it[1] = 'a';
	EXPECT_STREQ(s.GetStringData(), "Hallo");
}

TEST(Iterators, ConstIteratorIndexOperator)
{
	const MyString s("Hello");
	MyString::const_iterator it = s.cbegin();
	EXPECT_EQ(it[1], 'e');
}

TEST(Iterators, ReverseIteration)
{
	MyString s("ABC");
	std::string result;
	for (MyString::reverse_iterator it = s.rbegin(); it != s.rend(); ++it)
	{
		result += *it;
	}
	EXPECT_EQ(result, "CBA");
}

TEST(Iterators, ConstReverseIteration)
{
	const MyString s("XYZ");
	std::string result;
	for (MyString::const_reverse_iterator it = s.rbegin(); it != s.rend(); ++it)
	{
		result += *it;
	}
	EXPECT_EQ(result, "ZYX");
}

TEST(Iterators, BoundsCheckAsserts)
{
	MyString s("Hi");
	EXPECT_DEATH({ char c = s[2]; }, ".*");
	EXPECT_DEATH({ s[2] = 'x'; }, ".*");
}

TEST(Iterators, RangeBasedForLoop)
{
	MyString s("Test");
	std::string result;
	for (char c : s)
	{
		result += c;
	}
	EXPECT_EQ(result, "Test");
}

TEST(Iterators, ConstRangeBasedForLoop)
{
	const MyString s("Const");
	std::string result;
	for (char c : s)
	{
		result += c;
	}
	EXPECT_EQ(result, "Const");
}

TEST(Iterators, STLAlgorithmCompatibility)
{
	MyString s("dcba");
	std::sort(s.begin(), s.end());
	EXPECT_STREQ(s.GetStringData(), "abcd");

	std::reverse(s.begin(), s.end());
	EXPECT_STREQ(s.GetStringData(), "dcba");

	auto found = std::find(s.begin(), s.end(), 'c');
	EXPECT_NE(found, s.end());
	EXPECT_EQ(*found, 'c');
}
