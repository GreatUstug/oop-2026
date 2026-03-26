#include "FunctionsTypes.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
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
	std::string identifier1;
	std::string identifier2;
	std::string identifier3;
	char operation = operators::EQUAL;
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
				continue;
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
		throw std::invalid_argument("Unknown command: " + commandStr);

	CommandData data{ command, "", "", "", operators::EQUAL };
	//optional operation
	switch (command)
	{
	case Command::Var:
	case Command::Print:
		data.identifier1 = commandArgs;
		Trim(data.identifier1);
		if (data.identifier1.empty())
			throw std::invalid_argument("Command requires identifier");
		break;

	case Command::Let:
	case Command::Fn: {
		auto eqPos = commandArgs.find(operators::EQUAL);
		if (eqPos == std::string::npos || eqPos == 0)
			throw std::invalid_argument("Command requires name=expression");
		// отдельная функция, которая парсит аргументы и выплёвывает массив

		data.identifier1 = commandArgs.substr(0, eqPos);
		Trim(data.identifier1);

		std::string rest = commandArgs.substr(eqPos + 1);
		Trim(rest);

		if (data.identifier1.empty() || rest.empty())
			throw std::invalid_argument("Command requires name and value/expression");

		if (command == Command::Let)
		{
			data.identifier2 = rest;
		}
		else
		{
			size_t opPos = std::string::npos;
			char op = FindOperation(rest, opPos);

			if (opPos == std::string::npos)
			{
				data.identifier2 = rest;
			}
			else
			{
				data.identifier2 = rest.substr(0, opPos);
				data.identifier3 = rest.substr(opPos + 1);
				data.operation = op;
				Trim(data.identifier2);
				Trim(data.identifier3);

				if (data.identifier2.empty() || data.identifier3.empty())
					throw std::invalid_argument("Invalid function expression");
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
		calculator.Var(data.identifier1);
		break;
	case Command::Let:
		calculator.Let(data.identifier1, data.identifier2);
		break;
	case Command::Fn:
		calculator.Fn(data.identifier1, data.identifier2, data.identifier3, data.operation);
		break;
	case Command::Print:
		calculator.Print(data.identifier1);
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

