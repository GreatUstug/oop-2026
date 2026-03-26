#pragma once
#include <string>

struct FunctionDefinition
{
	std::string operand1;
	std::string operand2;
	char operation;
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
	constexpr char PLUG = '\0';
	//заглушка вместо = нуль терминат, например
}