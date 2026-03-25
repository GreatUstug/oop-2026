#include "Calculator.h"
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <string>
#include <iostream>
#include <iomanip>

Calculator::Calculator() = default;

void Calculator::ValidateIdentifier(const std::string& name) const
{
	if (name.empty())
	{
		throw std::runtime_error("The name of identifier is empty");
	}

	if (std::isdigit(name[0]))
	{
		throw std::runtime_error("The first symbol of identifier start must be a letter");
	}

	for (char c : name)
	{
		if (!std::isalnum(c) && c != '_')
		{
			throw std::runtime_error("Invalid identifier name format. It must contains letters, digits or '_'");
		}
	}
}

double Calculator::TryParseNumber(const std::string& str) const
{
	try
	{
		return std::stod(str);
	}
	catch (const std::invalid_argument&)
	{
		throw std::invalid_argument("");
	}
	catch (const std::out_of_range&)
	{
		throw std::out_of_range("Number is out of range");
	}
}

bool Calculator::IsIdentifierExists(const std::string& nameIdent) const
{
	return m_variables.count(nameIdent) > 0;
}

void Calculator::Var(const std::string& name)
{
	if (IsIdentifierExists(name))
	{
		throw std::invalid_argument("Error. Identifier exactly exists");
	}
	ValidateIdentifier(name);
	m_variables[name] = NAN;
	ClearCache();
}

void Calculator::Let(const std::string& name, const std::string& value)
{
	ValidateIdentifier(name);
	if (!IsIdentifierExists(name))
	{
		m_variables[name] = NAN;
	}
	try
	{
		double val = TryParseNumber(value);
		m_variables[name] = val;
	}
	catch (const std::invalid_argument&)
	{
		if (IsIdentifierExists(value))
		{
			m_variables[name] = m_variables[value];
		}
		else
		{
			throw std::runtime_error("Invalid value: not a number and not an existing identifier");
		}
	}
	ClearCache();
}

void Calculator::Print(const std::string& name) const 
{
	auto itVariable = m_variables.find(name);
	if (itVariable != m_variables.end())
	{
		std::cout << name << ':' << itVariable->second << std::endl;
		return;
	}
	throw std::runtime_error("Name does not exist");
}

void Calculator::PrintVars() const
{
	for (const auto& variable : m_variables)
	{
		PrintValue(variable.first, variable.second);
	}
}

void Calculator::PrintFns() const 
{
	for (const auto& fn : m_functions)
	{		
		double value = EvaluateFunction(fn.first);
		PrintValue(fn.first, value);
		std::cout << std::endl;
	}
}

void Calculator::PrintValue(const std::string& name, const double value) const 
{
	std::cout << std::fixed << std::setprecision(2);
	std::cout << name << ':' << value << std::endl;
}

void Calculator::Fn(const std::string& name, const std::string& operand1,
	const std::string& operand2, char operation)
{
	ValidateIdentifier(name);

	if (IsIdentifierExists(name) || IsFunctionExists(name))
	{
		throw std::invalid_argument("Error. Identifier exactly exists");
	}

	FunctionDefinition fn;
	fn.operand1 = operand1;
	fn.operand2 = operand2;
	fn.operation = operation;
	fn.isBinary = (operation != '=');

	m_functions[name] = fn;
}

bool Calculator::IsFunctionExists(const std::string& nameFunc) const
{
	return m_functions.count(nameFunc) > 0;
}

double Calculator::EvaluateFunction(const std::string& name) const
{
	auto cacheIt = m_cache.find(name);
	if (cacheIt != m_cache.end())
	{
		return cacheIt->second.value();
	}

	auto funcIt = m_functions.find(name);
	if (funcIt == m_functions.end())
	{
		throw std::runtime_error("Function does not exist");
	}

	const FunctionDefinition& fn = funcIt->second;

	double val1 = NAN;
	auto varIt1 = m_variables.find(fn.operand1);
	if (varIt1 != m_variables.end())
	{
		val1 = varIt1->second;
	}

	if (!fn.isBinary)
	{
		m_cache[name] = val1;
		return val1;
	}

	double val2 = NAN;
	auto varIt2 = m_variables.find(fn.operand2);
	if (varIt2 != m_variables.end())
	{
		val2 = varIt2->second;
	}

	if (std::isnan(val1) || std::isnan(val2))
	{
		return NAN;
	}

	double result = NAN;
	switch (fn.operation)
	{
	case '+':
		result = val1 + val2;
		break;
	case '-':
		result = val1 - val2;
		break;
	case '*':
		result = val1 * val2;
		break;
	case '/':
		if (val2 != 0)
		{
			result = val1 / val2;
		}
		break;
	}
	m_cache[name] = result;
	return result;
}

void Calculator::ClearCache()
{
	m_cache.clear();
}