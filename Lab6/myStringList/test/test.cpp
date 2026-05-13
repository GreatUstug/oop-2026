#include <algorithm>
#include <gtest/gtest.h>
#include <vector>
#include "../StringList.h"

TEST(StringListTest, DefaultConstructor)
{
	StringList list;
	EXPECT_EQ(list.GetSize(), 0);
	EXPECT_TRUE(list.IsEmpty());
}

TEST(StringListTest, CopyConstructor)
{
	StringList list1;
	list1.PushBack("A");
	list1.PushBack("B");
	list1.PushBack("C");

	StringList list2(list1);

	EXPECT_EQ(list2.GetSize(), 3);
	EXPECT_EQ(list1.GetSize(), 3);

	auto it = list2.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
	++it;
	EXPECT_EQ(*it, "C");
}

TEST(StringListTest, CopyConstructorEmptyList)
{
	StringList list1;
	StringList list2(list1);

	EXPECT_TRUE(list2.IsEmpty());
	EXPECT_EQ(list2.GetSize(), 0);
}

TEST(StringListTest, MoveConstructor)
{
	StringList list1;
	list1.PushBack("X");
	list1.PushBack("Y");
	size_t oldSize = list1.GetSize();

	StringList list2(std::move(list1));

	EXPECT_EQ(list2.GetSize(), oldSize);
	EXPECT_TRUE(list1.IsEmpty());
	EXPECT_EQ(list1.GetSize(), 0);

	auto it = list2.begin();
	EXPECT_EQ(*it, "X");
	++it;
	EXPECT_EQ(*it, "Y");
}

TEST(StringListTest, CopyAssignment)
{
	StringList list1;
	list1.PushBack("A");
	list1.PushBack("B");

	StringList list2;
	list2.PushBack("Z");

	list2 = list1;

	EXPECT_EQ(list2.GetSize(), 2);
	EXPECT_EQ(list1.GetSize(), 2);

	auto it = list2.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
}

TEST(StringListTest, CopyAssignmentSelfAssignment)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");

	list = list;

	EXPECT_EQ(list.GetSize(), 2);
	auto it = list.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
}

TEST(StringListTest, MoveAssignment)
{
	StringList list1;
	list1.PushBack("M1");
	list1.PushBack("M2");

	StringList list2;
	list2.PushBack("N1");

	list2 = std::move(list1);

	EXPECT_EQ(list2.GetSize(), 2);
	EXPECT_TRUE(list1.IsEmpty());

	auto it = list2.begin();
	EXPECT_EQ(*it, "M1");
	++it;
	EXPECT_EQ(*it, "M2");
}

TEST(StringListTest, PushBack)
{
	StringList list;
	list.PushBack("first");
	EXPECT_EQ(list.GetSize(), 1);

	list.PushBack("second");
	EXPECT_EQ(list.GetSize(), 2);

	auto it = list.begin();
	EXPECT_EQ(*it, "first");
	++it;
	EXPECT_EQ(*it, "second");
}

TEST(StringListTest, PushFront)
{
	StringList list;
	list.PushFront("first");
	EXPECT_EQ(list.GetSize(), 1);

	list.PushFront("second");
	EXPECT_EQ(list.GetSize(), 2);

	auto it = list.begin();
	EXPECT_EQ(*it, "second");
	++it;
	EXPECT_EQ(*it, "first");
}

TEST(StringListTest, PushBackAndPushFrontCombined)
{
	StringList list;
	list.PushBack("B");
	list.PushBack("C");
	list.PushFront("A");

	EXPECT_EQ(list.GetSize(), 3);

	auto it = list.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
	++it;
	EXPECT_EQ(*it, "C");
}

TEST(StringListTest, Clear)
{
	StringList list;
	list.PushBack("one");
	list.PushBack("two");
	list.PushBack("three");

	EXPECT_EQ(list.GetSize(), 3);

	list.Clear();
	EXPECT_TRUE(list.IsEmpty());
	EXPECT_EQ(list.GetSize(), 0);

	list.PushBack("new");
	EXPECT_EQ(list.GetSize(), 1);
	EXPECT_EQ(*list.begin(), "new");
}

TEST(StringListTest, ClearEmptyList)
{
	StringList list;
	list.Clear(); // не должно упасть
	EXPECT_TRUE(list.IsEmpty());
}

TEST(StringListTest, InsertAtBeginning)
{
	StringList list;
	list.PushBack("B");
	list.PushBack("C");

	list.Insert(list.cbegin(), "A");

	EXPECT_EQ(list.GetSize(), 3);
	auto it = list.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
	++it;
	EXPECT_EQ(*it, "C");
}

TEST(StringListTest, InsertAtMiddle)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("C");
	list.PushBack("D");

	auto it = list.begin();
	++it;
	list.Insert(it, "B");

	EXPECT_EQ(list.GetSize(), 4);

	std::vector<std::string> expected = { "A", "B", "C", "D" };
	std::vector<std::string> actual(list.begin(), list.end());
	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, InsertAtEnd)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");

	list.Insert(list.cend(), "C");

	EXPECT_EQ(list.GetSize(), 3);

	auto it = list.begin();
	EXPECT_EQ(*it, "A");
	++it;
	EXPECT_EQ(*it, "B");
	++it;
	EXPECT_EQ(*it, "C");
}

TEST(StringListTest, InsertIntoEmptyList)
{
	StringList list;
	list.Insert(list.cend(), "A");

	EXPECT_EQ(list.GetSize(), 1);
	EXPECT_EQ(*list.begin(), "A");
}

TEST(StringListTest, InsertReturnsIteratorToInsertedElement)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("C");

	auto it = list.begin();
	++it;
	auto inserted = list.Insert(it, "B");

	EXPECT_EQ(*inserted, "B");

	++inserted;
	EXPECT_EQ(*inserted, "C");
}


TEST(StringListTest, EraseFirst)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");

	list.Erase(list.cbegin());

	EXPECT_EQ(list.GetSize(), 2);

	auto it = list.begin();
	EXPECT_EQ(*it, "B");
	++it;
	EXPECT_EQ(*it, "C");
}

TEST(StringListTest, EraseMiddle)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");
	list.PushBack("D");

	auto it = list.begin();
	++it;
	list.Erase(it);

	EXPECT_EQ(list.GetSize(), 3);

	std::vector<std::string> expected = { "A", "C", "D" };
	std::vector<std::string> actual(list.begin(), list.end());
	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, EraseLast)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");

	auto it = list.end();
	--it;
	list.Erase(it);

	EXPECT_EQ(list.GetSize(), 2);

	auto it2 = list.begin();
	EXPECT_EQ(*it2, "A");
	++it2;
	EXPECT_EQ(*it2, "B");
}

TEST(StringListTest, EraseReturnsIteratorToNextElement)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");

	auto it = list.begin();
	++it;
	auto next = list.Erase(it);

	EXPECT_EQ(*next, "C");
}

TEST(StringListTest, EraseThrowsOnEnd)
{
	StringList list;
	list.PushBack("A");

	EXPECT_THROW(list.Erase(list.cend()), std::out_of_range);
}

TEST(StringListTest, EraseThrowsOnEmptyList)
{
	StringList list;
	EXPECT_THROW(list.Erase(list.cbegin()), std::out_of_range);
}

TEST(StringListTest, BeginEndIteration)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");

	std::vector<std::string> expected = { "A", "B", "C" };
	std::vector<std::string> actual;

	for (auto it = list.begin(); it != list.end(); ++it)
	{
		actual.push_back(*it);
	}

	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, ConstBeginEndIteration)
{
	StringList list;
	list.PushBack("X");
	list.PushBack("Y");

	const StringList& constRef = list;

	std::vector<std::string> expected = { "X", "Y" };
	std::vector<std::string> actual;

	for (auto it = constRef.begin(); it != constRef.end(); ++it)
	{
		actual.push_back(*it);
	}

	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, RangeBasedFor)
{
	StringList list;
	list.PushBack("one");
	list.PushBack("two");
	list.PushBack("three");

	std::vector<std::string> expected = { "one", "two", "three" };
	std::vector<std::string> actual;

	for (const auto& item : list)
	{
		actual.push_back(item);
	}

	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, ReverseIterators)
{
	StringList list;
	list.PushBack("first");
	list.PushBack("second");
	list.PushBack("third");

	std::vector<std::string> expected = { "third", "second", "first" };
	std::vector<std::string> actual;

	for (auto it = list.rbegin(); it != list.rend(); ++it)
	{
		actual.push_back(*it);
	}

	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, ConstReverseIterators)
{
	StringList list;
	list.PushBack("1");
	list.PushBack("2");
	list.PushBack("3");

	const StringList& constRef = list;

	std::vector<std::string> expected = { "3", "2", "1" };
	std::vector<std::string> actual;

	for (auto it = constRef.crbegin(); it != constRef.crend(); ++it)
	{
		actual.push_back(*it);
	}

	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, StdFind)
{
	StringList list;
	list.PushBack("banana");
	list.PushBack("apple");
	list.PushBack("cherry");

	auto it = std::find(list.begin(), list.end(), "apple");
	EXPECT_NE(it, list.end());
	EXPECT_EQ(*it, "apple");

	auto notFound = std::find(list.begin(), list.end(), "grape");
	EXPECT_EQ(notFound, list.end());
}

TEST(StringListTest, StdReverse)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	list.PushBack("C");
	list.PushBack("D");

	std::reverse(list.begin(), list.end());

	std::vector<std::string> expected = { "D", "C", "B", "A" };
	std::vector<std::string> actual(list.begin(), list.end());
	EXPECT_EQ(actual, expected);
}

TEST(StringListTest, StdCopy)
{
	StringList list;
	list.PushBack("one");
	list.PushBack("two");
	list.PushBack("three");

	std::vector<std::string> vec(3);
	std::copy(list.begin(), list.end(), vec.begin());

	std::vector<std::string> expected = { "one", "two", "three" };
	EXPECT_EQ(vec, expected);
}


TEST(StringListTest, ClearLargeListNoStackOverflow)
{
	StringList list;
	const int N = 100000;

	for (int i = 0; i < N; ++i)
	{
		list.PushBack("Element " + std::to_string(i));
	}

	EXPECT_EQ(list.GetSize(), N);

	list.Clear();
	EXPECT_TRUE(list.IsEmpty());
}

TEST(StringListTest, InsertStrongExceptionGuarantee)
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");

	auto it = list.begin();
	++it;
	list.Insert(it, "X");

	EXPECT_EQ(list.GetSize(), 3);
}

TEST(StringListTest, TestUBByIterator) 
{
	StringList list;
	list.PushBack("A");
	list.PushBack("B");
	auto it = list.begin();
	it++;
	list.Clear();
	list.Erase(it);
	it--;
	list.Erase(it);
}

int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}

//TODO: проверка на висячий итератор. проверка на значение строк после копирования и перемещения.