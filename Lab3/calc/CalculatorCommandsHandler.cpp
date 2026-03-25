#include "CalculatorCommandsHandler.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

const std::string CMD_VAR = "var";
const std::string CMD_LET = "let";
const std::string CMD_FN = "fn";
const std::string CMD_PRINT = "print";
const std::string CMD_PRINTVARS = "printvars";
const std::string CMD_PRINTFNS = "printfns";

enum class Command
{
	Var,
	Let,
	Fn,
	Print,
	PrintVars,
	PrintFns,
	Unknown
};

struct CommandData
{
	Command command;
	std::string identifier1;
	std::string identifier2;
	std::string identifier3;
	char operation = '=';
};

CommandData ReadCommand(const std::string& line);
Command StringToCommand(const std::string& str);
std::string ExtractNextToken(std::istringstream& iss);
bool IsOperationChar(char c);
void ParseFunctionExpression(const std::string& expr, std::string& operand1, std::string& operand2, char& operation);
void PerformCommand(Calculator& calculator, const CommandData& cmd);

void CalculatorCommandsHandler(Calculator& calculator)
{
	std::string line;
	while (std::getline(std::cin, line))
	{
		try
		{
			auto cmd = ReadCommand(line);
			PerformCommand(calculator, cmd);
		}
		catch (const std::exception& e)
		{
			std::cout << e.what() << std::endl;
		}
	}
}

std::string ExtractNextToken(std::istringstream& iss)
{
	std::string token;
	iss >> token;
	return token;
}

bool IsOperationChar(char c)
{
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '=';
}

void ParseFunctionExpression(const std::string& expr,  std::string& operand1, std::string& operand2, char& operation)
{
	for (size_t i = 0; i < expr.length(); ++i)
	{
		if (IsOperationChar(expr[i]))
		{
			operand1 = expr.substr(0, i);
			operation = expr[i];

			if (operation == '=')
			{
				operand2 = expr.substr(i + 1);
			}
			else
			{
				operand2 = expr.substr(i + 1);
			}
			return;
		}
	}
	operand1 = expr;
	operation = '=';
	operand2 = "";
}

CommandData ReadCommand(const std::string& line)
{
	std::istringstream iss(line);
	std::string commandStr;

	if (!(iss >> commandStr))
	{
		throw std::invalid_argument("Unknown command");
	}

	auto command = StringToCommand(commandStr);
	if (command == Command::Unknown)
	{
		throw std::invalid_argument("Unknown command");
	}

	CommandData cmdData;
	cmdData.command = command;

	switch (command)
	{
	case Command::Var: {
		std::string name = ExtractNextToken(iss);
		if (name.empty())
		{
			throw std::invalid_argument("Var requires identifier");
		}
		std::string next;
		iss >> next;
		if (next == "=")
		{
			name = ExtractNextToken(iss);
		}
		cmdData.identifier1 = name;
		break;
	}

	case Command::Let: {
		std::string name = ExtractNextToken(iss);
		if (name.empty())
		{
			throw std::invalid_argument("Let requires identifier");
		}
		// Ожидаем '='
		std::string eq;
		iss >> eq;
		if (eq != "=")
		{
			throw std::invalid_argument("Let requires '=' after identifier");
		}
		std::string value = ExtractNextToken(iss);
		if (value.empty())
		{
			throw std::invalid_argument("Let requires value");
		}
		cmdData.identifier1 = name;
		cmdData.identifier2 = value;
		break;
	}

	case Command::Fn: {
		std::string name = ExtractNextToken(iss);
		if (name.empty())
		{
			throw std::invalid_argument("Fn requires function name");
		}
		// Ожидаем '='
		std::string eq;
		iss >> eq;
		if (eq != "=")
		{
			throw std::invalid_argument("Fn requires '=' after function name");
		}

		// Читаем выражение функции - всё что осталось в строке
		std::string expression;
		std::string part;
		while (iss >> part)
		{
			if (!expression.empty())
				expression += " ";
			expression += part;
		}

		if (expression.empty())
		{
			throw std::invalid_argument("Fn requires expression");
		}

		// Удаляем пробелы из выражения для парсинга
		std::string compactExpr;
		for (char c : expression)
		{
			if (!std::isspace(c))
			{
				compactExpr += c;
			}
		}

		ParseFunctionExpression(compactExpr, cmdData.identifier2, cmdData.identifier3, cmdData.operation);
		cmdData.identifier1 = name;
		break;
	}

	case Command::Print: {
		std::string name = ExtractNextToken(iss);
		if (name.empty())
		{
			throw std::invalid_argument("Print requires identifier");
		}
		cmdData.identifier1 = name;
		break;
	}

	case Command::PrintVars:
	case Command::PrintFns:
		// Без аргументов
		break;

	default:
		throw std::invalid_argument("Unhandled command");
	}

	return cmdData;
}

Command StringToCommand(const std::string& str)
{
	if (str == CMD_VAR)
		return Command::Var;
	if (str == CMD_LET)
		return Command::Let;
	if (str == CMD_FN)
		return Command::Fn;
	if (str == CMD_PRINT)
		return Command::Print;
	if (str == CMD_PRINTVARS)
		return Command::PrintVars;
	if (str == CMD_PRINTFNS)
		return Command::PrintFns;
	return Command::Unknown;
}

void PerformCommand(Calculator& calculator, const CommandData& cmd)
{
	switch (cmd.command)
	{
	case Command::Var:
		calculator.Var(cmd.identifier1);
		break;

	case Command::Let:
		calculator.Let(cmd.identifier1, cmd.identifier2);
		break;

	case Command::Fn:
		calculator.Fn(cmd.identifier1, cmd.identifier2, cmd.identifier3, cmd.operation);
		break;

	case Command::Print:
		calculator.Print(cmd.identifier1);
		break;

	case Command::PrintVars:
		calculator.PrintVars();
		break;

	case Command::PrintFns:
		calculator.PrintFns();
		break;

	default:
		throw std::invalid_argument("Unhandled command");
	}
}