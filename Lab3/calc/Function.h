#pragma once
#include <string>
#include <vector>
class Function
{
public:
	explicit Function(const std::string& expression);

	std::string GetExpression() const;
	std::vector<std::string> GetDependencies() const;

private:
	std::string m_expression;
};
