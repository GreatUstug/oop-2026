#include <iostream>
#include "./DateStreams.h"
#include "./Date.h"

int main()
{
	try
	{
		Date date;
		while (std::cin >> date)
		{
			std::cout << date << '\n';
		}
	}
	catch (const std::exception& e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	return 0;
}