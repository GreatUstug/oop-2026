#include "EquationHandler.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

struct EquationRoot4
{
	int numRoots;
	double roots[4];
};

const size_t NEEDED_COUNT_OF_KOEFS = 5;
const double INVALID_KOEF_OF_BISQUARE_ROOT = 0;
const double EXPANENT = 1e-12;

std::vector<double> GetKoefsFromLine(const std::string& str);
void CheckIsKoefsValid(const std::vector<double>& koefs);
EquationRoot4 Solve4(double a, double b, double c, double d, double e);
EquationRoot4 SolveByChangeMethod(double a, double b, double c);
EquationRoot4 SolveByFerrari(double a, double b, double c, double d, double e);
double SolveCubicOneReal(double a, double b, double c);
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
			PrintRoots(roots);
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
		throw std::invalid_argument("The count of koefs to this equation must be " + std::to_string(NEEDED_COUNT_OF_KOEFS));
	if (koefs[0] == INVALID_KOEF_OF_BISQUARE_ROOT)
		throw std::invalid_argument("The koef of bisquare root must be not equal " + std::to_string(INVALID_KOEF_OF_BISQUARE_ROOT));

};

EquationRoot4 Solve4(double a, double b, double c, double d, double e)
{
	//EquationRoot4 roots = b == 0 && d == 0 ? ChangeMethod(a, c, e) : ;
	if (b == 0 && d == 0)
	{
		return SolveByChangeMethod(a, c, e);
	}
	return SolveByFerrari(a, b, c, d, e);
};

EquationRoot4 SolveByChangeMethod(double a, double b, double c) 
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
	else if (fabs(t1) < 1e-12)
	{
		result.roots[idx++] = 0;
	}

	 if (t2 > EXPANENT)
	{
		result.roots[idx++] = sqrt(t2);
		result.roots[idx++] = -sqrt(t2);
	}
	else if (fabs(t2) < 1e-12)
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

EquationRoot4 SolveByFerrari(double a, double b, double c, double d, double e)
{
	double B = b / a;
	double C = c / a;
	double D = d / a;
	double E = e / a;

	double B2 = B * B;
	double B3 = B2 * B;
	double B4 = B3 * B;

	double p = C - 3 * B2 / 8;
	double q = D - B * C / 2 + B3 / 8;
	double r = E - B * D / 4 + B2 * C / 16 - 3 * B4 / 256;

	if (fabs(q) < EXPANENT)
	{
		EquationRoot4 temp = SolveByChangeMethod(1, p, r);
		EquationRoot4 result;
		result.numRoots = temp.numRoots;
		for (int i = 0; i < temp.numRoots; ++i)
			result.roots[i] = temp.roots[i] - B / 4;
		return result;
	}

	double m = SolveCubicOneReal(2 * p, p * p - 4 * r, -q * q);

	if (m < -EXPANENT)
		throw std::domain_error("No real roots (m < 0)");

	m = fmax(m, 0);
	double beta = sqrt(m);
	double alpha = (p + m) / 2;
	double gamma = -q / (2 * beta);

	EquationRoot4 result;
	result.numRoots = 0;

	double disc1 = beta * beta - 4 * (alpha - gamma);
	if (disc1 >= -EXPANENT)
	{
		disc1 = fmax(disc1, 0);
		double sqrt_disc1 = sqrt(disc1);
		double y1 = (beta + sqrt_disc1) / 2;
		double y2 = (beta - sqrt_disc1) / 2;
		result.roots[result.numRoots++] = y1 - B / 4;
		if (disc1 > EXPANENT)
			result.roots[result.numRoots++] = y2 - B / 4;
	}

	double disc2 = beta * beta - 4 * (alpha + gamma);
	if (disc2 >= -EXPANENT)
	{
		disc2 = fmax(disc2, 0);
		double sqrt_disc2 = sqrt(disc2);
		double y3 = (-beta + sqrt_disc2) / 2;
		double y4 = (-beta - sqrt_disc2) / 2;
		result.roots[result.numRoots++] = y3 - B / 4;
		if (disc2 > EXPANENT)
			result.roots[result.numRoots++] = y4 - B / 4;
	}

	if (result.numRoots == 0)
		throw std::domain_error("No real roots");

	return result;
}

double SolveCubicOneReal(double a, double b, double c) 
{
	double p = b - a * a / 3;
	double q = 2 * a * a * a / 27 - a * b / 3 + c;

	double discriminant = q * q / 4 + p * p * p / 27;

	if (discriminant >= 0)
	{
		double u = cbrt(-q / 2 + sqrt(discriminant)) + cbrt(-q / 2 - sqrt(discriminant));
		return u - a / 3;
	}
	else
	{
		double phi = acos(-q / 2 / sqrt(-p * p * p / 27));
		double u = 2 * sqrt(-p / 3) * cos(phi / 3);
		return u - a / 3;
	}
}

void PrintRoots(const EquationRoot4& roots)
{
	for (int i = 0; i < roots.numRoots; i++)
	{
		std::cout << roots.roots[i];
		if (i + 1 < roots.numRoots)
			std::cout << " ";
	}
	std::cout << std::endl;
};