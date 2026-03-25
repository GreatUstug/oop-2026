#include <windows.h>
#include <iostream>
#include "./dictionary.h"
#include "./args.h"

int main(int argc, char* argv[])
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try
	{
		ProcessDictionary(GetDictionaryFilename(argc, argv));
		return 0;
	}
	catch (const std::runtime_error& error)
	{
		std::cerr << error.what() << std::endl;
		return 1;
	}
}