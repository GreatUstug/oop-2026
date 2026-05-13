#include <iostream>
#include <vector>
#include "SportsmenExample.h"
#include "FindMaxEx.h"

int main()
{
	std::vector<Athlete> athletes = {
		{ "Ivan Ivanov", 180, 75 },
		{ "Petr Petrov", 195, 85 },
		{ "Sidor Sidorov", 175, 90 },
		{ "Aleksey Alekseyev", 190, 78 }
	};

	Athlete maxByHeight;
	if (FindMaxEx(athletes, maxByHeight, CompareByHeight()))
	{
		std::cout << "Sportsmen with maximum height: " << maxByHeight << std::endl;
	}

	Athlete maxByWeight;
	if (FindMaxEx(athletes, maxByWeight, CompareByWeight()))
	{
		std::cout << "Sportsmen with maximum weight: " << maxByWeight << std::endl;
	}

	return 0;
}