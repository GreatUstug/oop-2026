#include "vector.h"
#include "iostream"

int main()
{
	try
	{
		ProcessVector();
	}
	catch (const std::exception& error)
	{
		std::cerr << error.what() << std::endl;
		return 1;
	}
	return 0;
}