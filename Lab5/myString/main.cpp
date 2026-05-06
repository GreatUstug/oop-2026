#include <iostream>
#include "MyString.h"
#include "MyStringOps.h"

int main()
{
	try
	{
		MyString str;
		std::cin >> str;
		std::cout << str << std::endl;
		return 0;
	}
	catch (const std::exception& error)
	{
		std::cout << error.what() << '\n';
		return 1;
	}
}