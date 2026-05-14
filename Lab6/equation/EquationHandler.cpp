#include "EquationHandler.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct EquationRoot4
{
	int numRoots;
	double roots[4];
};

const size_t NEEDED_COUNT_OF_KOEFS = 5;
const double INVALID_KOEF_OF_BISQUARE_ROOT = 0;
const double EPSILON = 1e-9;

std::vector<double> GetKoefsFromLine(const std::string& str);
void CheckIsKoefsValid(const std::vector<double>& koefs);
EquationRoot4 Solve4(double a, double b, double c, double d, double e);
EquationRoot4 SolveByChangeMethod(double a, double b, double c);
EquationRoot4 SolveByFerrari(double a, double b, double c, double d, double e);
double SolveCubicOneReal(double a, double b, double c);
void PrintRoots(std::ostream& out, const EquationRoot4& roots);
EquationRoot4 SortResult(const EquationRoot4& result);
int SolveQuadratic(double a, double b, double c, double roots[2]);

void EquationHandler(std::istream& in, std::ostream& out)
{
	std::string str;
	while (getline(in, str))
	{
		if (str.empty())
			continue;
		try
		{
			std::vector<double> koefs = GetKoefsFromLine(str);
			EquationRoot4 roots = Solve4(koefs[0], koefs[1], koefs[2], koefs[3], koefs[4]);
			PrintRoots(out, roots);
		}
		catch (const std::exception& error)
		{
			out << error.what() << '\n';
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
		throw std::invalid_argument("The count of koefs to this equation must be "
			+ std::to_string(NEEDED_COUNT_OF_KOEFS));
	if (koefs[0] == INVALID_KOEF_OF_BISQUARE_ROOT)
		throw std::invalid_argument("The koef of bisquare root must be not equal "
			+ std::to_string(INVALID_KOEF_OF_BISQUARE_ROOT));
	for (double k : koefs)
	{
		if (std::isnan(k) || std::isinf(k))
			throw std::invalid_argument("Every coeffient can't be NaN or inf double");
	}
};

EquationRoot4 Solve4(double a, double b, double c, double d, double e)
{

	return SolveByFerrari(a, b, c, d, e);
};

int SolveQuadratic(double a, double b, double c, double roots[2])
{
	if (fabs(a) < EPSILON)
	{
		throw std::invalid_argument("Coefficient a cannot be zero in quadratic equation");
	}

	double discriminant = b * b - 4 * a * c;

	if (discriminant < -EPSILON)
	{
		return 0;
	}

	if (fabs(discriminant) < EPSILON)
	{
		roots[0] = -b / (2 * a);
		return 1;
	}

	double sqrt_disc = sqrt(discriminant);
	roots[0] = (-b + sqrt_disc) / (2 * a);
	roots[1] = (-b - sqrt_disc) / (2 * a);
	return 2;
}

EquationRoot4 SolveByChangeMethod(double a, double b, double c)
{
	EquationRoot4 result;
	result.numRoots = 0;

	double t_roots[2];
	int num_t_roots = SolveQuadratic(a, b, c, t_roots);

	if (num_t_roots == 0)
	{
		throw std::domain_error("The equation has no real roots");
	}

	int idx = 0;

	for (int i = 0; i < num_t_roots; i++)
	{
		double t = t_roots[i];
		if (t > EPSILON)
		{
			double sqrt_t = sqrt(t);
			result.roots[idx++] = sqrt_t;
			result.roots[idx++] = -sqrt_t;
		}
		else if (fabs(t) < EPSILON)
		{
			result.roots[idx++] = 0;
		}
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

	if (fabs(q) < EPSILON)
	{
		EquationRoot4 temp = SolveByChangeMethod(1, p, r);
		EquationRoot4 result;
		result.numRoots = temp.numRoots;
		for (int i = 0; i < temp.numRoots; ++i)
			result.roots[i] = temp.roots[i] - B / 4;
		return result;
	}

	double m = SolveCubicOneReal(2 * p, p * p - 4 * r, -q * q);

	if (m < -EPSILON)
		throw std::domain_error("No real roots (m < 0)");

	m = fmax(m, 0);
	double beta = sqrt(m);
	if (beta < EPSILON)
	{
		throw std::domain_error("No real roots (beta too small)");
	}
	double alpha = (p + m) / 2;
	double gamma = -q / (2 * beta);

	EquationRoot4 result;
	result.numRoots = 0;

	double temp_roots[2];
	int num_roots;

	// Первое квадратное уравнение: y^2 + beta*y + (alpha + gamma) = 0
	num_roots = SolveQuadratic(1, beta, alpha + gamma, temp_roots);
	for (int i = 0; i < num_roots; i++)
	{
		result.roots[result.numRoots++] = temp_roots[i] - B / 4;
	}

	// Второе квадратное уравнение: y^2 - beta*y + (alpha - gamma) = 0
	num_roots = SolveQuadratic(1, -beta, alpha - gamma, temp_roots);
	for (int i = 0; i < num_roots; i++)
	{
		result.roots[result.numRoots++] = temp_roots[i] - B / 4;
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

	if (fabs(discriminant) < EPSILON)
	{
		double u = cbrt(-q / 2);
		return u - a / 3;
	}
	else if (discriminant >= 0)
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

void PrintRoots(std::ostream& out, const EquationRoot4& result)
{
	EquationRoot4 sortedResult = SortResult(result);
	for (int i = 0; i < sortedResult.numRoots; i++)
	{
		out << sortedResult.roots[i];
		if (i + 1 < sortedResult.numRoots)
			out << " ";
	}
	out << std::endl;
};

EquationRoot4 SortResult(const EquationRoot4& result)
{
	EquationRoot4 sortedResult = result;
	int uniqueCount = 0;
	for (int i = 0; i < sortedResult.numRoots; i++)
	{
		bool isDuplicate = false;
		for (int j = 0; j < uniqueCount; j++)
		{
			if (fabs(result.roots[i] - result.roots[j]) < EPSILON)
			{
				isDuplicate = true;
				break;
			}
		}
		if (!isDuplicate)
		{
			sortedResult.roots[uniqueCount++] = result.roots[i];
		}
	}
	sortedResult.numRoots = uniqueCount;
	std::sort(sortedResult.roots, sortedResult.roots + sortedResult.numRoots);
	return sortedResult;
}