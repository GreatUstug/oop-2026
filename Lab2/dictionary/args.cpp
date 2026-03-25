#include "args.h"
#include <iostream>
#include <string>

std::string GetDictionaryFilename(int argc, char* argv[])
{
	std::string dictionaryFile;
	if (argc == 1)
	{
		dictionaryFile = "";
	}
	else if (argc == 2)
	{
		dictionaryFile = argv[1];
	}
	else
	{
		throw std::runtime_error("USAGE: " + std::string(argv[0]) + " <DICTIONARY_FILE>");
	}
	return dictionaryFile;
}