#include "./ShapesHandler.h"
#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{
	if (argc >= 2)
	{
		std::ifstream inputFile(argv[1]);
		if (!inputFile.is_open())
		{
			std::cerr << "Error: Cannot open file " << argv[1] << std::endl;
			return 1;
		}
		ShapesHandler(inputFile);	
	}
	else
	{
		ShapesHandler();
	}

	return 0;
}