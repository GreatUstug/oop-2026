#include <cctype>
#include <cmath>
#include <iostream>
#include <stack>
#include <stdexcept>
#include <string>
#include <iomanip>
#include "./Calculator.h"
#include "./FunctionsTypes.h"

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
		throw std::invalid_argument("Invalid argument");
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

bool Calculator::IsFunctionExists(const std::string& nameFunc) const
{
	return m_functions.count(nameFunc) > 0;
}

void Calculator::Var(const std::string& name)
{
	if (IsIdentifierExists(name) || IsFunctionExists(name))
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

void Calculator::Fn(const std::string& name, const std::string& operand1,
	const std::string& operand2, std::optional<char> operation)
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
	fn.isBinary = (operation != std::nullopt);
	m_functions[name] = fn;
}

void Calculator::Print(const std::string& name) const
{
	auto itVariable = m_variables.find(name);
	if (itVariable != m_variables.end())
	{
		std::cout << std::fixed << std::setprecision(m_OUTPUT_PRECISION);
		std::cout << name << ':' << itVariable->second << std::endl;
		return;
	}
	throw std::runtime_error("Name does not exist");
}

void Calculator::PrintVars() const
{
	std::cout << std::fixed << std::setprecision(m_OUTPUT_PRECISION);
	for (const auto& variable : m_variables)
	{
		std::cout << variable.first << ':' << variable.second << std::endl;
	}
}

void Calculator::PrintFns() const
{
	std::cout << std::fixed << std::setprecision(m_OUTPUT_PRECISION);
	for (const auto& fn : m_functions)
	{
		double value = EvaluateFunction(fn.first);
		std::cout << fn.first << ':' << value << std::endl;
	}
}

void Calculator::ClearCache()
{
	m_cache.clear();
}

std::optional<double> Calculator::TryGetCachedValue(const std::string& id) const
{
	if (auto it = m_variables.find(id); it != m_variables.end())
		return it->second;
	if (auto it = m_cache.find(id); it != m_cache.end() && it->second.has_value())
		return it->second.value();
	return std::nullopt;
}

double Calculator::EvaluateFunction(const std::string& targetName) const
{
	if (auto it = m_cache.find(targetName); it != m_cache.end() && it->second.has_value())
		return it->second.value();

	std::stack<std::string> stack;
	stack.push(targetName);

	while (!stack.empty())
	{
		const std::string& currId = stack.top();

		if (auto val = TryGetCachedValue(currId); val.has_value())
		{
			m_cache[currId] = val.value();
			stack.pop();
			continue;
		}

		auto funcIt = m_functions.find(currId);
		if (funcIt == m_functions.end())
			throw std::runtime_error("Function does not exist: " + currId);

		const FunctionDefinition& fn = funcIt->second;

		auto val1 = TryGetCachedValue(fn.operand1);
		auto val2 = fn.isBinary ? TryGetCachedValue(fn.operand2) : std::optional<double>{};

		if (val1.has_value() && (!fn.isBinary || val2.has_value()))
		{
			double result = fn.isBinary ? CalculateResult(val1.value(), fn.operation, val2.value()) : val1.value();
			m_cache[currId] = result;
			stack.pop();
		}
		else
		{
			if (!val1.has_value())
				stack.push(fn.operand1);
			else if (!val2.has_value())
				stack.push(fn.operand2);
		}
	}

	return m_cache.at(targetName).value();
}

double Calculator::CalculateResult(double val1, std::optional<char> operation, double val2) const
{
	if (std::isnan(val1) || std::isnan(val2))
	{
		return NAN;
	}

	if (!operation.has_value())
	{
		return val1; // унарная функция - возвращаем первый операнд
	}

	switch (operation.value())
	{
	case operators::ADD:
		return val1 + val2;
	case operators::SUB:
		return val1 - val2;
	case operators::MUL:
		return val1 * val2;
	case operators::DIV:
		return (val2 != 0) ? (val1 / val2) : NAN;
	default:
		return val1;
	}
}