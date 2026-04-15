#include "DateHandler.h"
#include <iostream>

void DataHandler() 
{
	try 
	{
		std::cout << "Test" << std::endl;
	} catch (const std::exception& error) 
	{
		std::cout << error.what() << std::endl;
	}
}
