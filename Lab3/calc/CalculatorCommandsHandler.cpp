#include "FunctionsTypes.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <optional>
#include <vector>
#include <functional>
#include "CalculatorCommandsHandler.h"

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
CommandData ParseCommand(const std::string& line);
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

std::unordered_map<std::string, CommandHandler> InitCalculatorCommandHandlers()
{
	std::unordered_map<std::string, CommandHandler> handlers;

	handlers[command::VAR] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) 
	{
		if (args.empty())
		{
			throw std::invalid_argument("Var requires identifier");
		}
		calc.Var(args[0]);
	};

	handlers[command::LET] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) 
	{
		if (args.size() < 2)
		{
			throw std::invalid_argument("Let requires name and value");
		}
		calc.Let(args[0], args[1]);
	};

	handlers[command::FN] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char> op) 
	{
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

	handlers[command::PRINT] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) 
	{
		if (args.empty())
		{
			throw std::invalid_argument("Print requires identifier");
		}
		calc.Print(args[0]);
	};

	handlers[command::PRINT_VARS] = [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) 
	{
		calc.PrintVars();
	};

	handlers[command::PRINT_FNS] = [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) {
		calc.PrintFns();
	};

	return handlers;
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

ParsedArguments GetArgsForCommand(const std::string& commandStr, const std::string& commandArgs) 
{
	ParsedArguments parsedData;
	if (commandStr == command::VAR || commandStr == command::PRINT)
	{
		if (commandArgs.empty())
		{
			throw std::invalid_argument("Command requires identifier");
		}
		parsedData.args.push_back(commandArgs);
	}
	else if (commandStr == command::LET || commandStr == command::FN)
	{
		auto eqPos = commandArgs.find(operators::EQUAL);
		if (eqPos == std::string::npos || eqPos == 0)
		{
			throw std::invalid_argument("Command requires name=expression");
		}

		std::string identifier = commandArgs.substr(0, eqPos);
		Trim(identifier);

		parsedData.args.push_back(identifier);

		std::string expression = commandArgs.substr(eqPos + 1);
		Trim(expression);

		if (identifier.empty() || expression.empty())
		{
			throw std::invalid_argument("Command requires name and value/expression");
		}

		if (commandStr == command::LET)
		{
			parsedData.args.push_back(expression);
		}
		else
		{
			size_t opPos = std::string::npos;
			std::optional<char> op = FindOperation(expression, opPos);

			if (!op.has_value())
			{
				parsedData.args.push_back(expression);
				parsedData.args.push_back("");
				parsedData.operation = std::nullopt;
			}
			else
			{
				std::string operand1 = expression.substr(0, opPos);
				std::string operand2 = expression.substr(opPos + 1);
				Trim(operand1);
				Trim(operand2);

				if (operand1.empty() || operand2.empty())
				{
					throw std::invalid_argument("Invalid function expression: operands cannot be empty");
				}

				parsedData.args.push_back(operand1);
				parsedData.args.push_back(operand2);
				parsedData.operation = op;
			}
		}
	}
	return parsedData;
}
	//лямбда на аргументы. подаем арги и выполняем аргумент. парсинг сразу в команду +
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
