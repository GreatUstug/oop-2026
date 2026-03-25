#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "./polish.h"
//разделить ошибки.
const std::string EXIT = "-e";
const char PLUS = '+';
const char MULTIPLE = '*';
const char OPEN_BRACKET = '(';
const char CLOSE_BRACKET = ')';


int ProcessLine(const std::string& str);
int ProcessExpression(std::istream& input);
int ParseNumber(std::istream& input);
bool IsOperation(char ch);
int ApplyOperation(char op, const std::vector<int>& args);
void SkipSpaces(std::istream& input);
char ReadOperation(std::istream& input);
void ProcessOpenBracket(std::istream& input, std::vector<char>& opStack,
	std::vector<int>& argCountStack);
void ProcessCloseBracket(std::istream& input, std::vector<int>& valueStack,
	std::vector<char>& opStack, std::vector<int>& argCountStack);
void ProcessNumber(std::istream& input, std::vector<int>& valueStack,
	std::vector<int>& argCountStack);
void ValidateFinalState(const std::vector<char>& opStack,
	const std::vector<int>& argCountStack,
	const std::vector<int>& valueStack);

void ProcessPolishNotation()
{
	std::string str;
	std::cout << "Input your expression or -e for exit" << std::endl;
	while (getline(std::cin, str))
	{
		if (str == EXIT)
		{
			break;
		}
		int result = ProcessLine(str);
		std::cout << result << std::endl;
	}
}

int ProcessLine(const std::string& str)
{
	if (str.empty())
	{
		throw std::runtime_error("Empty line");
	}
	std::istringstream iss(str);
	return ProcessExpression(iss);
}

int ProcessExpression(std::istream& input)
{
	//использовать стл стэк
	std::vector<int> valueStack;
	std::vector<char> opStack;
	std::vector<int> argCountStack;
	char ch;

	while (input.get(ch))
	{
		if (ch == ' ' || ch == '\t')
		{
			continue;
		}

		if (ch == OPEN_BRACKET)
		{
			ProcessOpenBracket(input, opStack, argCountStack);
		}
		else if (ch == CLOSE_BRACKET)
		{
			ProcessCloseBracket(input, valueStack, opStack, argCountStack);
		}
		else if (std::isdigit(ch) || ch == '-')
		{
			ProcessNumber(input, valueStack, argCountStack);
		}
		else
		{
			throw std::runtime_error("Invalid character");
		}
	}

	ValidateFinalState(opStack, argCountStack, valueStack);
	return valueStack[0];
}

void ProcessOpenBracket(std::istream& input, std::vector<char>& opStack,
	std::vector<int>& argCountStack)
{
	char op = ReadOperation(input);
	opStack.push_back(op);
	argCountStack.push_back(0);
}

char ReadOperation(std::istream& input)
{
	SkipSpaces(input);

	char op;
	if (!input.get(op))
	{
		throw std::runtime_error("Missing operation after '('");
	}

	if (!IsOperation(op))
	{
		throw std::runtime_error("Invalid operation");
	}

	return op;
}

void SkipSpaces(std::istream& input)
{
	while (input.peek() == ' ' || input.peek() == '\t')
	{
		input.get();
	}
}

bool IsOperation(char ch)
{
	return ch == PLUS || ch == MULTIPLE;
}

void ProcessCloseBracket(std::istream& input, std::vector<int>& valueStack,
	std::vector<char>& opStack, std::vector<int>& argCountStack)
{
	if (opStack.empty() || argCountStack.empty())
	{
		throw std::runtime_error("Unexpected close bracket");
	}

	char op = opStack.back();
	int argCount = argCountStack.back();

	opStack.pop_back();
	argCountStack.pop_back();

	if (argCount == 0)
	{
		throw std::runtime_error("No arguments for operation");
	}

	std::vector<int> args;
	for (int i = 0; i < argCount; i++)
	{
		if (valueStack.empty())
		{
			throw std::runtime_error("Not enough arguments");
		}
		args.insert(args.begin(), valueStack.back());
		valueStack.pop_back();
	}

	int result = ApplyOperation(op, args);
	valueStack.push_back(result);

	if (!argCountStack.empty())
	{
		argCountStack.back()++;
	}
}

void ProcessNumber(std::istream& input, std::vector<int>& valueStack,
	std::vector<int>& argCountStack)
{
	if (argCountStack.empty())
	{
		throw std::runtime_error("Number outside expression");
	}

	input.unget();
	int number = ParseNumber(input);
	valueStack.push_back(number);
	argCountStack.back()++;
}


//исправить парсинг чисел. облегчить, считывать сразу числа
int ParseNumber(std::istream& input)
{
	std::string numberStr;

	if (input.peek() == '-')
	{
		numberStr += input.get();
	}

	while (std::isdigit(input.peek()))
	{
		numberStr += input.get();
	}

	try
	{
		return std::stoi(numberStr);
	}
	catch (const std::invalid_argument&)
	{
		throw std::runtime_error("Invalid number");
	}
}

int ApplyOperation(char op, const std::vector<int>& args)
{
	if (args.empty())
	{
		throw std::runtime_error("No arguments");
	}

	int result = 0;

	if (op == PLUS)
	{
		for (const int& arg : args)
		{
			result += arg;
		}
	}
	else
	{
		result = 1;
		for (const int& arg : args)
		{
			result *= arg;
		}
	}
	return result;
}

void ValidateFinalState(const std::vector<char>& opStack,
	const std::vector<int>& argCountStack,
	const std::vector<int>& valueStack)
{
	if (!opStack.empty() || !argCountStack.empty())
	{
		throw std::runtime_error("Unclosed brackets");
	}

	if (valueStack.size() != 1)
	{
		throw std::runtime_error("Invalid expression");
	}
}
