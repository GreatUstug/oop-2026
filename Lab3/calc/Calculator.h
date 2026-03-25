#pragma once
#include <cmath>
#include <map>
#include <string>
#include <optional>

class Calculator
{
public:
	Calculator();

	void Var(const std::string& name);
	void Let(const std::string& name, const std::string& value);
	void Fn(const std::string& name, const std::string& operand1,
		const std::string& operand2 = "", char operation = '=');
	void Print(const std::string& name) const;
	void PrintVars() const;
	void PrintFns() const;

private:
	struct FunctionDefinition
	{
		std::string operand1;
		std::string operand2;
		char operation;
		bool isBinary = false;
	};
	std::map<std::string, double> m_variables;
	std::map<std::string, FunctionDefinition> m_functions;

	void ValidateIdentifier(const std::string& name) const;
	double TryParseNumber(const std::string& str) const;
	bool IsIdentifierExists(const std::string& nameIdent) const;
	bool IsFunctionExists(const std::string& nameFunc) const;
	double EvaluateFunction(const std::string& name) const;
	void PrintValue(const std::string& name, const double value) const;
	mutable std::map<std::string, std::optional<double>> m_cache;
	void ClearCache();
};