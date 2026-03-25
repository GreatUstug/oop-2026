#include "args.h"
#include <iostream>
#include <string>

const int MIN_VALUE_UPPERBOUND = 0;
const int MAX_VALUE_UPPERBOUND = 100000000;

int GetUpperbound(int argc, char* argv[])
{
	if (argc != 2)
	{
		std::string exception = "";
		exception += "USAGE: ";
		exception += argv[0];
		exception += " <UPPERBOUND>";
		throw std::runtime_error(exception);
	}

	int upperBound;
	try
	{
		upperBound = std::stoi(argv[1]);
	}
	catch (const std::invalid_argument&)
	{
		throw std::runtime_error("ERROR! UPPERBOUND MUST BE A NUMBER!");
	}

	if (upperBound < MIN_VALUE_UPPERBOUND || upperBound > MAX_VALUE_UPPERBOUND)
	{
		throw std::runtime_error("ERROR! UPPERBOUND MUST BE BETWEEN 0 AND 100,000,000!");
	}

	return upperBound;
}