#include "MyStringOps.h"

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