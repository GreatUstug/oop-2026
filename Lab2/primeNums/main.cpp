#include "primeNums.h"
#include "args.h"
#include "iostream"
#include <string>

int main(int argc, char* argv[])
{
	try
	{
		ProcessEratosphenSieve(GetUpperbound(argc, argv));
		return 0;
	}
	catch (const std::runtime_error& error)
	{
		std::cerr << error.what() << std::endl;
		return 1;
	}
}
