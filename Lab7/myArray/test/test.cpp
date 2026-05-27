#include <gtest/gtest.h>
#include <string>
#include "../MyArray.h"
TEST(MyArrayTest, DefaultConstructorCreatesEmptyArray)
{
	MyArray<int> arr;
	EXPECT_EQ(arr.GetSize(), 0);
	EXPECT_EQ(arr.GetCapacity(), 0);
}

TEST(MyArrayTest, PushBackAddsElementToArray)
{
	MyArray<int> arr;
	arr.PushBack(42);
	EXPECT_EQ(arr.GetSize(), 1);
	EXPECT_EQ(arr[0], 42);
}

TEST(MyArrayTest, PushBackMultipleElements)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);
	EXPECT_EQ(arr.GetSize(), 3);
	EXPECT_EQ(arr[0], 10);
	EXPECT_EQ(arr[1], 20);
	EXPECT_EQ(arr[2], 30);
}

TEST(MyArrayTest, PushBackTriggersCapacityGrowth)
{
	MyArray<int> arr;
	size_t initialCapacity = arr.GetCapacity();
	for (int i = 0; i < 10; ++i)
	{
		arr.PushBack(i);
	}
	EXPECT_GT(arr.GetCapacity(), initialCapacity);
	EXPECT_EQ(arr.GetSize(), 10);
}
TEST(MyArrayTest, OperatorAccessReturnsCorrectElement)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	EXPECT_EQ(arr[0], 10);
	EXPECT_EQ(arr[1], 20);
}

TEST(MyArrayTest, OperatorAccessModifiesElement)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr[0] = 100;
	arr[1] = 200;
	EXPECT_EQ(arr[0], 100);
	EXPECT_EQ(arr[1], 200);
}

TEST(MyArrayTest, OperatorOutOfRangeThrowsException)
{
	MyArray<int> arr;
	arr.PushBack(10);
	EXPECT_THROW(arr[1], std::out_of_range);
	EXPECT_THROW(arr[100], std::out_of_range);
}

TEST(MyArrayTest, ConstOperatorAccessWorks)
{
	MyArray<int> arr;
	arr.PushBack(42);
	const MyArray<int>& constArr = arr;
	EXPECT_EQ(constArr[0], 42);
	EXPECT_THROW(constArr[1], std::out_of_range);
}
TEST(MyArrayTest, ResizeToLargerSizeInitializesWithDefault)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.Resize(5);
	EXPECT_EQ(arr.GetSize(), 5);
	EXPECT_EQ(arr[0], 10);
	EXPECT_EQ(arr[1], 20);
	EXPECT_EQ(arr[2], 0);
	EXPECT_EQ(arr[3], 0);
	EXPECT_EQ(arr[4], 0);
}

TEST(MyArrayTest, ResizeToSmallerSizeTruncates)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);
	arr.Resize(2);
	EXPECT_EQ(arr.GetSize(), 2);
	EXPECT_EQ(arr[0], 10);
	EXPECT_EQ(arr[1], 20);
}

TEST(MyArrayTest, ResizeToSameSizeDoesNothing)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	size_t oldSize = arr.GetSize();
	arr.Resize(oldSize);
	EXPECT_EQ(arr.GetSize(), oldSize);
	EXPECT_EQ(arr[0], 10);
	EXPECT_EQ(arr[1], 20);
}

TEST(MyArrayTest, ResizeWithDefaultConstructor)
{
	MyArray<std::string> arr;
	arr.PushBack("Hello");
	arr.Resize(3);
	EXPECT_EQ(arr.GetSize(), 3);
	EXPECT_EQ(arr[0], "Hello");
	EXPECT_EQ(arr[1], "");
	EXPECT_EQ(arr[2], "");
}

TEST(MyArrayTest, ClearRemovesAllElements)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);
	arr.Clear();
	EXPECT_EQ(arr.GetSize(), 0);
}

TEST(MyArrayTest, ClearAllowsNewElements)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.Clear();
	arr.PushBack(100);
	EXPECT_EQ(arr.GetSize(), 1);
	EXPECT_EQ(arr[0], 100);
}

TEST(MyArrayTest, CopyConstructorCreatesDeepCopy)
{
	MyArray<int> arr1;
	arr1.PushBack(10);
	arr1.PushBack(20);

	MyArray<int> arr2(arr1);
	EXPECT_EQ(arr2.GetSize(), 2);
	EXPECT_EQ(arr2[0], 10);
	EXPECT_EQ(arr2[1], 20);

	arr1[0] = 100;
	EXPECT_EQ(arr2[0], 10);
}

TEST(MyArrayTest, CopyConstructorWithEmptyArray)
{
	MyArray<int> arr1;
	MyArray<int> arr2(arr1);
	EXPECT_EQ(arr2.GetSize(), 0);
	EXPECT_EQ(arr2.GetCapacity(), 0);
}

TEST(MyArrayTest, AssignmentOperatorWorks)
{
	MyArray<int> arr1;
	arr1.PushBack(10);
	arr1.PushBack(20);

	MyArray<int> arr2;
	arr2.PushBack(30);
	arr2 = arr1;

	EXPECT_EQ(arr2.GetSize(), 2);
	EXPECT_EQ(arr2[0], 10);
	EXPECT_EQ(arr2[1], 20);
}

TEST(MyArrayTest, SelfAssignmentDoesNothing)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr = arr;
	EXPECT_EQ(arr.GetSize(), 1);
	EXPECT_EQ(arr[0], 10);
}

TEST(MyArrayTest, AssignmentToEmptyArray)
{
	MyArray<int> arr1;
	arr1.PushBack(10);
	arr1.PushBack(20);

	MyArray<int> arr2;
	arr2 = arr1;
	EXPECT_EQ(arr2.GetSize(), 2);
	EXPECT_EQ(arr2[0], 10);
}

TEST(MyArrayTest, MoveAssignmentTransfersOwnership)
{
	MyArray<int> arr1;
	arr1.PushBack(10);
	arr1.PushBack(20);

	MyArray<int> arr2;
	arr2 = std::move(arr1);

	EXPECT_EQ(arr2.GetSize(), 2);
	EXPECT_EQ(arr2[0], 10);
	EXPECT_EQ(arr2[1], 20);
	EXPECT_EQ(arr1.GetSize(), 0);
}

TEST(MyArrayTest, MoveAssignmentToSelf)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr = std::move(arr);
	EXPECT_EQ(arr.GetSize(), 1);
	EXPECT_EQ(arr[0], 10);
}

TEST(MyArrayTest, BeginEndIteratorsWork)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);

	int sum = 0;
	for (auto it = arr.begin(); it != arr.end(); ++it)
	{
		sum += *it;
	}
	EXPECT_EQ(sum, 60);
}

TEST(MyArrayTest, BeginEndWithEmptyArray)
{
	MyArray<int> arr;
	EXPECT_EQ(arr.begin(), arr.end());
}

TEST(MyArrayTest, ConstBeginEndIteratorsWork)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);

	const MyArray<int>& constArr = arr;
	int sum = 0;
	for (auto it = constArr.begin(); it != constArr.end(); ++it)
	{
		sum += *it;
	}
	EXPECT_EQ(sum, 30);
}

TEST(MyArrayTest, RBeginREndIteratorsWork)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);

	int sum = 0;
	for (auto it = arr.rbegin(); it != arr.rend(); ++it)
	{
		sum += *it;
	}
	EXPECT_EQ(sum, 60);
}

TEST(MyArrayTest, RBeginREndReverseOrder)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);

	auto it = arr.rbegin();
	EXPECT_EQ(*it, 30);
	++it;
	EXPECT_EQ(*it, 20);
	++it;
	EXPECT_EQ(*it, 10);
}

TEST(MyArrayTest, ConstRBeginREndIteratorsWork)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.PushBack(30);

	const MyArray<int>& constArr = arr;
	int sum = 0;
	for (auto it = constArr.rbegin(); it != constArr.rend(); ++it)
	{
		sum += *it;
	}
	EXPECT_EQ(sum, 60);
}

TEST(MyArrayTest, RangeBasedForLoopWorks)
{
	MyArray<int> arr;
	arr.PushBack(1);
	arr.PushBack(2);
	arr.PushBack(3);

	int sum = 0;
	for (int x : arr)
	{
		sum += x;
	}
	EXPECT_EQ(sum, 6);
}

TEST(MyArrayTest, ConstRangeBasedForLoopWorks)
{
	MyArray<int> arr;
	arr.PushBack(1);
	arr.PushBack(2);
	arr.PushBack(3);

	const MyArray<int>& constArr = arr;
	int sum = 0;
	for (int x : constArr)
	{
		sum += x;
	}
	EXPECT_EQ(sum, 6);
}

TEST(MyArrayTest, WorksWithStrings)
{
	MyArray<std::string> arr;
	arr.PushBack("Hello");
	arr.PushBack("World");

	EXPECT_EQ(arr.GetSize(), 2);
	EXPECT_EQ(arr[0], "Hello");
	EXPECT_EQ(arr[1], "World");

	arr[0] = "Hi";
	EXPECT_EQ(arr[0], "Hi");
}

TEST(MyArrayTest, StringsWithResize)
{
	MyArray<std::string> arr;
	arr.PushBack("Hello");
	arr.Resize(3);

	EXPECT_EQ(arr.GetSize(), 3);
	EXPECT_EQ(arr[0], "Hello");
	EXPECT_EQ(arr[1], "");
	EXPECT_EQ(arr[2], "");
}
TEST(MyArrayTest, WorksWithDoubles)
{
	MyArray<double> arr;
	arr.PushBack(3.14);
	arr.PushBack(2.718);

	EXPECT_EQ(arr.GetSize(), 2);
	EXPECT_DOUBLE_EQ(arr[0], 3.14);
	EXPECT_DOUBLE_EQ(arr[1], 2.718);
}

TEST(MyArrayTest, CapacityDoublesWhenFull)
{
	MyArray<int> arr;
	size_t prevCapacity = arr.GetCapacity();

	for (int i = 0; i < 20; ++i)
	{
		arr.PushBack(i);
		if (arr.GetSize() > prevCapacity && prevCapacity > 0)
		{
			EXPECT_GE(arr.GetCapacity(), prevCapacity * 2);
			prevCapacity = arr.GetCapacity();
		}
		else if (prevCapacity == 0 && arr.GetSize() == 1)
		{
			prevCapacity = arr.GetCapacity();
		}
	}
}

TEST(MyArrayTest, OutOfRangeThrowsCorrectly)
{
	MyArray<int> arr;
	arr.PushBack(1);
	arr.PushBack(2);

	EXPECT_THROW(arr[2], std::out_of_range);
	EXPECT_THROW(arr[100], std::out_of_range);
	EXPECT_NO_THROW(arr[0]);
	EXPECT_NO_THROW(arr[1]);
}

TEST(MyArrayTest, OperationsAfterClear)
{
	MyArray<int> arr;
	arr.PushBack(10);
	arr.PushBack(20);
	arr.Clear();

	EXPECT_EQ(arr.GetSize(), 0);

	arr.PushBack(30);
	arr.PushBack(40);
	EXPECT_EQ(arr.GetSize(), 2);
	EXPECT_EQ(arr[0], 30);
	EXPECT_EQ(arr[1], 40);
}

TEST(MyArrayTest, MultipleCopiesAreIndependent)
{
	MyArray<int> arr1;
	for (int i = 0; i < 5; ++i)
	{
		arr1.PushBack(i);
	}

	MyArray<int> arr2 = arr1;
	MyArray<int> arr3 = arr2;

	arr1[0] = 100;
	arr2[1] = 200;

	EXPECT_EQ(arr1[0], 100);
	EXPECT_EQ(arr2[0], 0);
	EXPECT_EQ(arr3[0], 0);

	EXPECT_EQ(arr1[1], 1);
	EXPECT_EQ(arr2[1], 200);
	EXPECT_EQ(arr3[1], 1);
}

int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}