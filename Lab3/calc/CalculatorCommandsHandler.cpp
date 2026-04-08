#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <optional>
#include <vector>
#include <functional>
#include "CalculatorCommandsHandler.h"
#include "FunctionsTypes.h"

namespace command
{
	const std::string VAR = "var";
	const std::string LET = "let";
	const std::string FN = "fn";
	const std::string PRINT = "print";
	const std::string PRINT_VARS = "printvars";
	const std::string PRINT_FNS = "printfns";
	const std::string UNKNOWN = "unknown";
};

// std::optional operation +
// использования вектора для передачи аргументов, чтобы не хранить несколько сразу за ненадобностью +
struct CommandData
{
	std::string commandName;
	std::vector<std::string> args;
	std::optional<char> operation = std::nullopt;
};

struct ParsedArguments
{
	std::vector<std::string> args;
	std::optional<char> operation;
};

using CommandHandler = std::function<void(Calculator&, const std::vector<std::string>&, std::optional<char>)>;
using Handlers = std::unordered_map<std::string, CommandHandler>;

Handlers InitCalculatorCommandHandlers();
CommandHandler CreateVarCommand();
CommandHandler CreateLetCommand();
CommandHandler CreateFnCommand();
CommandHandler CreatePrintCommand();
CommandHandler CreatePrintFnsCommand();
CommandHandler CreatePrintVarsCommand();
CommandData ParseCommand(const std::string& line);
ParsedArguments GetArgsForCommand(const std::string& commandStr, const std::string& commandArgs);
void Trim(std::string& str);
std::optional<char> FindOperation(const std::string& expr, size_t& opPos);
void ExecuteCommand(Calculator& calculator, const CommandData& data, const Handlers& handlers);

void CalculatorCommandsHandler(Calculator& calculator)
{
	std::string line;
	Handlers handlers = InitCalculatorCommandHandlers();
	while (std::getline(std::cin, line))
	{
		try
		{
			if (line.empty())
			{
				continue;
			}
			auto cmd = ParseCommand(line);
			ExecuteCommand(calculator, cmd, handlers);
		}
		catch (const std::exception& error)
		{
			std::cout << error.what() << std::endl;
		}
	}
}
//разбить функцию инит хендлерс на множество маленьких и получается просто создавать так мапу

std::unordered_map<std::string, CommandHandler> InitCalculatorCommandHandlers()
{
	return {
		{ command::VAR, CreateVarCommand() },
		{ command::LET, CreateLetCommand() },
		{ command::FN, CreateFnCommand() },
		{ command::PRINT, CreatePrintCommand() },
		{ command::PRINT_VARS, CreatePrintVarsCommand() },
		{ command::PRINT_FNS, CreatePrintFnsCommand() }
	};
}

//парсинг внедрить сразу в функции создания обработчиков
CommandHandler CreateVarCommand()
{
	return [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {

		if (args.empty())
		{
			throw std::invalid_argument("Var requires identifier");
		}
		calc.Var(args[0]);
	};
}

CommandHandler CreateLetCommand()
{
	return [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {
		if (args.size() < 2)
		{
			throw std::invalid_argument("Let requires name and value");
		}
		calc.Let(args[0], args[1]);
	};
}

CommandHandler CreateFnCommand()
{
	return [](Calculator& calc, const std::vector<std::string>& args, std::optional<char> op) {
		if (args.size() < 2)
		{
			throw std::invalid_argument("Fn requires name and expression");
		}

		if (args.size() == 2)
		{
			calc.Fn(args[0], args[1], "", std::nullopt);
		}
		else if (args.size() == 3)
		{
			calc.Fn(args[0], args[1], args[2], op);
		}
		else
		{
			throw std::invalid_argument("Invalid count of arguments for function FN");
		}
	};
}

CommandHandler CreatePrintCommand()
{
	return [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {
		if (args.empty())
		{
			throw std::invalid_argument("Print requires identifier");
		}
		calc.Print(args[0]);
	};
}

CommandHandler CreatePrintVarsCommand()
{
	return [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) {
		calc.PrintVars();
	};
}

CommandHandler CreatePrintFnsCommand()
{
	return [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) {
		calc.PrintFns();
	};
}

// отдельная функция, которая парсит аргументы и выплёвывает массив
CommandData ParseCommand(const std::string& line)
{
	std::istringstream ss(line);
	std::string commandStr, commandArgs;

	if (ss >> commandStr)
	{
		std::getline(ss, commandArgs);
	}

	Trim(commandArgs);

	CommandData data{ commandStr, {}, std::nullopt };
	ParsedArguments parsedData = GetArgsForCommand(commandStr, commandArgs);
	data.args = std::move(parsedData.args);
	data.operation = parsedData.operation;
	
	return data;
}

//упростить
ParsedArguments GetArgsForCommand(const std::string& commandStr, const std::string& commandArgs)
{
	if (commandStr == command::PRINT_FNS || commandStr == command::PRINT_VARS)
	{
		return { {}, std::nullopt };
	}

	if (commandStr == command::VAR || commandStr == command::PRINT)
	{
		if (commandArgs.empty())
			throw std::invalid_argument("Command requires identifier");
		return { { commandArgs }, std::nullopt };
	}

	auto eqPos = commandArgs.find(operators::EQUAL);
	if (eqPos == std::string::npos || eqPos == 0)
		throw std::invalid_argument("Command requires name=expression");

	std::string id = commandArgs.substr(0, eqPos);
	std::string expr = commandArgs.substr(eqPos + 1);
	Trim(id);
	Trim(expr);

	if (id.empty() || expr.empty())
		throw std::invalid_argument("Command requires name and value/expression");

	ParsedArguments result;
	result.args = { id };

	if (commandStr == command::LET)
	{
		result.args.push_back(expr);
		return result;
	}

	size_t opPos = std::string::npos;
	auto op = FindOperation(expr, opPos);

	if (!op)
	{
		result.args = { id, expr, "" };
	}
	else
	{
		std::string op1 = expr.substr(0, opPos);
		std::string op2 = expr.substr(opPos + 1);
		Trim(op1);
		Trim(op2);

		if (op1.empty() || op2.empty())
			throw std::invalid_argument("Invalid function expression: operands cannot be empty");

		result.args = { id, op1, op2 };
		result.operation = op;
	}

	return result;
}	//лямбда на аргументы. подаем арги и выполняем аргумент. парсинг сразу в команду +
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

std::optional<char> FindOperation(const std::string& expr, size_t& opPos)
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
	return std::nullopt;
}

void ExecuteCommand(Calculator& calculator, const CommandData& data, const Handlers& handlers)
{
	auto handlersIt = handlers.find(data.commandName);
	if (handlersIt == handlers.end())
	{
		throw std::invalid_argument("Unknown command: " + data.commandName);
	}
	handlersIt->second(calculator, data.args, data.operation);
}