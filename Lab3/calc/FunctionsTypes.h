#pragma once
#include <string>
#include <optional>

struct FunctionDefinition
{
	std::string operand1;
	std::string operand2;
	std::optional<char> operation;
	bool isBinary = false;
};
// нейминг namespace
namespace operators
{
	constexpr char ADD = '+';
	constexpr char SUB = '-';
	constexpr char MUL = '*';
	constexpr char DIV = '/';
	constexpr char EQUAL = '=';
	//заглушка вместо = нуль терминат, например
}