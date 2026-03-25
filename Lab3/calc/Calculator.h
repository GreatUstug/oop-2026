#pragma once
#include <cmath>
#include <map>
#include <string>

class Calculator
{
public:
	Calculator();

	void Var(const std::string& name);
	void Let(const std::string& name, const std::string& value);
	void Print(const std::string& name) const;
	void PrintVars() const;
	void PrintFns() const;

private:
	std::map<std::string, double> m_variables;
	std::map<std::string, double> m_functions;

	void ValidateIdentifier(const std::string& name) const;
	double TryParseNumber(const std::string& str) const;
	bool IsIdentifierExactlyExists(const std::string& nameIdent) const;
	bool IsFunctionExactlyExists(const std::string& nameFunc) const;
};