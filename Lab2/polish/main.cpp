#include <iostream>
#include "./polish.h"
int main()
{
	try
	{
		ProcessPolishNotation();
		return 0;
	}
	catch (const std::runtime_error& error)
	{
		std::cout << error.what() << std::endl;
		return 1;
	}
}