#include "EquationHandler.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>

struct EquationRoot4
{
	double numRoots;
	double roots[4];
};

EquationRoot4 Solve4(double a, double b, double c, double d, double e);
std::vector<double> GetKoefsFromLine(const std::string& str);

void EquationHandler(std::istream& in, std::ostream& out) 
{
	std::string str;
	while (getline(in, str))
	{
		try
		{
			std::vector<double> koefs = GetKoefsFromLine(str);
		}
		catch (const std::exception& error)
		{
			std::cout << error.what() << '\n';
		}
	}
};

std::vector<double> GetKoefsFromLine(const std::string& str) 
{
	std::vector<double> koefs;
	std::istringstream iss(str);
	std::string koef;
	while (iss >> koef)
	{
		try
		{
			koefs.push_back(std::stod(koef));
		}
		catch (const std::invalid_argument&)
		{
			throw std::invalid_argument("The koef of equalition must be a number!");
		}
	}
};

EquationRoot4 Solve4(double a, double b, double c, double d, double e) 
{
};
