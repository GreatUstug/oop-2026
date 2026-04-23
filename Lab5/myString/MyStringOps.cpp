#include "MyStringOps.h"

MyString operator+(const MyString& left, const MyString& right) 
{
	MyString result(left);
	result += right;
	return result;
};
MyString operator+(const MyString& left, const char* right) 
{
	MyString result(left);
	result += right;
	return result;
};
MyString operator+(const char* left, const MyString& right) 
{
	MyString result(left);
	result += right;
	return result;
};
MyString operator+(const MyString& left, const std::string& right) 
{
	MyString result(left);
	result += MyString(right);
	return result;
};
MyString operator+(const std::string& left, const MyString& right) 
{
	MyString result(left);
	result += right;
	return result;
};

bool operator==(const MyString& left, const MyString& right)
{
	if (left.GetLength() != right.GetLength())
	{
		return false;
	}

	const char* leftData = left.GetStringData();
	const char* rightData = right.GetStringData();

	for (size_t i = 0; i < left.GetLength(); i++)
	{
		if (leftData[i] != rightData[i])
		{
			return false;
		}
	}
	return true;
}

bool operator!=(const MyString& left, const MyString& right)
{
	return !(left == right);
}

bool operator>(const MyString& left, const MyString& right)
{
	size_t leftLen = left.GetLength();
	size_t rightLen = right.GetLength();
	if (leftLen != rightLen)
	{
		return leftLen > rightLen;
	}
	size_t minLen = leftLen < rightLen ? leftLen : rightLen;

	const char* leftData = left.GetStringData();
	const char* rightData = right.GetStringData();

	for (size_t i = 0; i < minLen; i++)
	{
		if (leftData[i] != rightData[i])
		{
			return leftData[i] > rightData[i];
		}
	}
}

bool operator<(const MyString& left, const MyString& right)
{
	size_t leftLen = left.GetLength();
	size_t rightLen = right.GetLength();
	if (leftLen != rightLen)
	{
		return leftLen < rightLen;
	}
	size_t minLen = leftLen < rightLen ? leftLen : rightLen;

	const char* leftData = left.GetStringData();
	const char* rightData = right.GetStringData();

	for (size_t i = 0; i < minLen; i++)
	{
		if (leftData[i] != rightData[i])
		{
			return leftData[i] < rightData[i];
		}
	}
}

bool operator>=(const MyString& left, const MyString& right)
{
	return !(left < right);
}

bool operator<=(const MyString& left, const MyString& right)
{
	return !(left > right);
}

std::ostream& operator<<(std::ostream& os, const MyString& str)
{
	os << str.GetStringData();
	return os;
}

std::istream& operator>>(std::istream& is, MyString& str)
{
	std::string buffer;
	is >> buffer;
	str = MyString(buffer);
	return is;
}