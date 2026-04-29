#include "EquationHandler.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

struct EquationRoot4
{
	double numRoots;
	double roots[4];
};

const size_t NEEDED_COUNT_OF_KOEFS = 5;
const double INVALID_KOEF_OF_BISQUARE_ROOT = 0;
const double EXPANENT = 1e-12;

std::vector<double> GetKoefsFromLine(const std::string& str);
void CheckIsKoefsValid(const std::vector<double>& koefs);
EquationRoot4 Solve4(double a, double b, double c, double d, double e);
void PrintRoots(const EquationRoot4& roots);

void EquationHandler(std::istream& in, std::ostream& out) 
{
	std::string str;
	while (getline(in, str))
	{
		if (str.empty()) continue;
		try
		{
			std::vector<double> koefs = GetKoefsFromLine(str);
			EquationRoot4 roots = Solve4(koefs[0], koefs[1], koefs[2], koefs[3], koefs[4]);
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
	CheckIsKoefsValid(koefs);
	return koefs;
};

void CheckIsKoefsValid(const std::vector<double>& koefs) 
{
	if (koefs.size() != NEEDED_COUNT_OF_KOEFS)
		throw std::invalid_argument("The count of koefs to this equation must be " + NEEDED_COUNT_OF_KOEFS);
	if (koefs[0] == INVALID_KOEF_OF_BISQUARE_ROOT)
		throw std::invalid_argument("The koef of bisquare root must be not equal " + std::to_string(INVALID_KOEF_OF_BISQUARE_ROOT));

};

EquationRoot4 Solve4(double a, double b, double c, double d, double e)
{
	//EquationRoot4 roots = b == 0 && d == 0 ? ChangeMethod(a, c, e) : ;
	EquationRoot4 roots;
	if (b == 0 && d == 0)
	{
		roots = ChangeMethod(a, c, e);
	}
};

EquationRoot4 ChangeMethod(double a, double b, double c) 
{
	EquationRoot4 result;
	result.numRoots = 0;

	double discriminant = b * b - 4 * a * c;

	 if (discriminant < EXPANENT)
	{
		throw std::domain_error("The equation has no real roots");
	}

	double t1 = (-b + sqrt(discriminant)) / (2 * a);
	double t2 = (-b - sqrt(discriminant)) / (2 * a);

	int idx = 0;

	 if (t1 > EXPANENT)
	{
		result.roots[idx++] = sqrt(t1);
		result.roots[idx++] = -sqrt(t1);
	}
	else if (fabs(t1) < 1e-12) // t1 == 0
	{
		result.roots[idx++] = 0;
	}

	 if (t2 > EXPANENT)
	{
		result.roots[idx++] = sqrt(t2);
		result.roots[idx++] = -sqrt(t2);
	}
	else if (fabs(t2) < 1e-12) // t2 == 0
	{
		result.roots[idx++] = 0;
	}

	result.numRoots = idx;

	if (result.numRoots == 0)
	{
		throw std::domain_error("The equation has no real roots");
	}

	return result;
}

void PrintRoots(const EquationRoot4& roots) 
{

};