#include "./vector.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using Nums = std::vector<float>;
std::string GetSequence(std::istream& in);
std::vector<float> ReadNumbers(std::istream& in);
void CheckMultiplicationOverflow(float num, float multiplier);
std::vector<float> ProcessNumbers(Nums nums);
void PrintNumbers(Nums nums);

void ProcessVector()
{
	std::istringstream iss(GetSequence(std::cin));
	Nums nums = ReadNumbers(iss);
	nums = ProcessNumbers(nums);
	PrintNumbers(nums);
}

// отказаться от строк в исключениях
std::string GetSequence(std::istream& in)
{
	std::string str;
	getline(in, str);
	return str;
}

std::vector<float> ReadNumbers(std::istream& in)
{
	std::string numStr;
	try
	{
		float num;
		Nums nums;
		while (in >> numStr)
		{
			num = std::stof(numStr);
			nums.push_back(num);
		}
		return nums;
	}
	catch (const std::invalid_argument&)
	{
		throw std::runtime_error("ERROR. INVALID TYPE OF ARGUMENT " + numStr + "! MUST BE FLOAT!");
	}
}

Nums ProcessNumbers(Nums nums)
{
	if (nums.empty())
	{
		return nums;
	}

	float minValue = *std::min_element(nums.begin(), nums.end());

	if (minValue != 0 && (std::abs(minValue) > 1 || std::abs(minValue) < 1))
	{
		for (const float& num : nums)
		{
			CheckMultiplicationOverflow(num, minValue);
		}
	}

	// использовать стл алгоритм для перебора
	std::transform(nums.begin(), nums.end(), nums.begin(),
		[&minValue](float num) { return num * minValue; });

	return nums;
}

void CheckMultiplicationOverflow(float num, float multiplier)
{
	if (num == 0)
	{
		return;
	}

	float absNum = std::abs(num);
	float absMult = std::abs(multiplier);

	if (absNum > std::numeric_limits<float>::max() / absMult)
	{
		throw std::runtime_error("THE VALUE " + std::to_string(num) + " AFTER MULTIPLICATION BY " + std::to_string(multiplier) + " WOULD OVERFLOW!");
	}

	if (absNum < std::numeric_limits<float>::min() / absMult )
	{
		throw std::runtime_error("THE VALUE " + std::to_string(num) + " AFTER MULTIPLICATION BY " + std::to_string(multiplier) + " WOULD UNDERFLOW!");
	}
}

void PrintNumbers(Nums nums)
{
	std::sort(nums.begin(), nums.end());
	std::cout << std::fixed << std::setprecision(3);
	for (float num : nums)
	{
		std::cout << num << ' ';
	}
	std::cout << std::endl;
}