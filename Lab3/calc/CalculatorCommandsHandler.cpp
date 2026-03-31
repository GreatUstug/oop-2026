#include "FunctionsTypes.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <optional>
#include <vector>
#include "CalculatorCommandsHandler.h"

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

//std::optional operation
struct CommandData
{
	Command command;
	std::vector<std::string> args;
	std::optional<char> operation = operators::EQUAL;
};

CommandData ParseCommand(const std::string& line);
void Trim(std::string& str);
Command StringToCommand(const std::string& str);
char FindOperation(const std::string& expr, size_t& opPos);
void ExecuteCommand(Calculator& calculator, const CommandData& data);

void CalculatorCommandsHandler(Calculator& calculator)
{
	std::string line;
	while (std::getline(std::cin, line))
	{
		try
		{
			if (line.empty())
			{
				continue;
			}
			auto cmd = ParseCommand(line);
			ExecuteCommand(calculator, cmd);
		}
		catch (const std::exception& error)
		{
			std::cout << error.what() << std::endl;
		}
	}
}

CommandData ParseCommand(const std::string& line)
{
	std::istringstream ss(line);
	std::string commandStr, commandArgs;

	if (ss >> commandStr)
		std::getline(ss, commandArgs);

	Trim(commandArgs);
	auto command = StringToCommand(commandStr);

	if (command == Command::Unknown)
	{
		throw std::invalid_argument("Unknown command: " + commandStr);
	}

	CommandData data{ command, {}, std::nullopt };
	// std::optional operation
	switch (command)
	{
	case Command::Var:
	case Command::Print:
		if (commandArgs.empty())
		{
			throw std::invalid_argument("Command requires identifier");
		}
		data.args.push_back(commandArgs);
		break;
	case Command::Let:
	case Command::Fn: {
		auto eqPos = commandArgs.find(operators::EQUAL);
		if (eqPos == std::string::npos || eqPos == 0)
		{
			throw std::invalid_argument("Command requires name=expression");
		}
		// отдельная функция, которая парсит аргументы и выплёвывает массив

		std::string identifier = commandArgs.substr(0, eqPos);
		Trim(identifier);

		data.args.push_back(identifier);

		std::string expression = commandArgs.substr(eqPos + 1);
		Trim(expression);

		if (identifier.empty() || expression.empty())
		{
			throw std::invalid_argument("Command requires name and value/expression");
		}

		if (command == Command::Let)
		{
			data.args.push_back(expression);
		}
		else
		{
			size_t opPos = std::string::npos;
			char op = FindOperation(expression, opPos);

			if (opPos == std::string::npos)
			{
				data.args.push_back(expression);
				data.args.push_back("");
				data.operation = std::nullopt;
			}
			else
			{
				std::string operand1 = expression.substr(0, opPos);
				std::string operand2 = expression.substr(opPos + 1);
				Trim(operand1);
				Trim(operand2);

				if (operand1.empty() || operand2.empty())
					throw std::invalid_argument("Invalid function expression: operands cannot be empty");

				data.args.push_back(operand1);
				data.args.push_back(operand2);
				data.operation = op;
			}
		}
		break;
	}

	case Command::PrintVars:
	case Command::PrintFns:
		break;

	default:
		break;
	}

	return data;
}
//лямбда на аргументы. подаем арги и выполняем аргумент. парсинг сразу в команду
//std::function CreatePrintVarsCommand() {
//	return [](std::vector<std::string>) {
//
//	};
//}

void Trim(std::string& str)
{
	auto start = str.find_first_not_of(" \t\r\n");
	if (start == std::string::npos)
	{
		str.clear();
		return;
	}
	auto end = str.find_last_not_of(" \t\r\n");
	str = str.substr(start, end - start + 1);
}

Command StringToCommand(const std::string& str)
{
	static const std::unordered_map<std::string, Command> CMD_MAP = {
		{ "var", Command::Var },
		{ "let", Command::Let },
		{ "fn", Command::Fn },
		{ "print", Command::Print },
		{ "printvars", Command::PrintVars },
		{ "printfns", Command::PrintFns }
	};

	auto it = CMD_MAP.find(str);
	return it != CMD_MAP.end() ? it->second : Command::Unknown;
}

static char FindOperation(const std::string& expr, size_t& opPos)
{
	for (char op : { operators::ADD, operators::SUB, operators::MUL, operators::DIV })
	{
		auto pos = expr.find(op);
		if (pos != std::string::npos && (opPos == std::string::npos || pos < opPos))
		{
			opPos = pos;
			return op;
		}
	}
	opPos = std::string::npos;
	return operators::EQUAL;
}

void ExecuteCommand(Calculator& calculator, const CommandData& data)
{
	switch (data.command)
	{
	case Command::Var:
		if (data.args.empty())
			throw std::invalid_argument("Var requires identifier");
		calculator.Var(data.args[0]);
		break;

	case Command::Let:
		if (data.args.size() < 2)
			throw std::invalid_argument("Let requires name and value");
		calculator.Let(data.args[0], data.args[1]);
		break;

	case Command::Fn:
		if (data.args.size() < 2)
			throw std::invalid_argument("Fn requires name and expression");

		if (data.args.size() == 2)
		{
			calculator.Fn(data.args[0], data.args[1], "", operators::NONE);
		}
		else if (data.args.size() >= 3)
		{
			char operation = data.operation.value_or(operators::NONE);
			calculator.Fn(data.args[0], data.args[1], data.args[2], operation);
		}
		break;

	case Command::Print:
		if (data.args.empty())
			throw std::invalid_argument("Print requires identifier");
		calculator.Print(data.args[0]);
		break;

	case Command::PrintVars:
		calculator.PrintVars();
		break;

	case Command::PrintFns:
		calculator.PrintFns();
		break;

	default:
		break;
	}
}
