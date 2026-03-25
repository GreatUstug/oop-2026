#include "Function.h"
#include <vector>
Function::Function(const std::string& expression)
	: m_expression(expression)
{
}

std::string Function::GetExpression() const
{
	return m_expression;
}

std::vector<std::string> Function::GetDependencies() const
{
	return {}; // пока пусто
}