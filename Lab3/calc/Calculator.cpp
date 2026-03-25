#include "Calculator.h"
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <string>
#include <iostream>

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

bool Calculator::IsIdentifierExactlyExists(const std::string& nameIdent) const
{
	return m_variables.count(nameIdent) > 0;
}

void Calculator::Var(const std::string& name)
{
	if (IsIdentifierExactlyExists(name))
	{
		throw std::invalid_argument("Error. Identifier exactly exists");
	}
	ValidateIdentifier(name);
	m_variables[name] = NAN;
}

void Calculator::Let(const std::string& name, const std::string& value)
{
	ValidateIdentifier(name);
	if (!IsIdentifierExactlyExists(name))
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
		if (IsIdentifierExactlyExists(value))
		{
			m_variables[name] = m_variables[value];
		}
		else
		{
			throw std::runtime_error("Invalid value: not a number and not an existing identifier");
		}
	}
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
		std::cout << variable.first << ':' << variable.second << std::endl;
	}
}

void Calculator::PrintFns() const 
{
	for (const auto& function : m_functions)
	{
		std::cout << function.first << ':' << function.second << std::endl;
	}
}

bool Calculator::IsFunctionExactlyExists(const std::string& nameFunc) const
{
	return m_functions.count(nameFunc) > 0;
}