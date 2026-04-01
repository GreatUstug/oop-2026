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
	const std::string VAR = Var;
	const std::string LET = Let;
	const std::string FN = Fn;
	const std::string PRINT = Print;
	const std::string PRINT_VARS = PrintVars;
	const std::string PRINT_FNS = PrintFns;
	const std::string UNKNOWN = Unknown;
};

// std::optional operation +
// использования вектора для передачи аргументов, чтобы не хранить несколько сразу за ненадобностью +
struct CommandData
{
	std::string commandName;
	std::vector<std::string> args;
	std::optional<char> operation = operators::EQUAL;
};

using CommandHandler = std::function<void(Calculator&, const std::vector<std::string>&, std::optional<char>)>;
using Handlers = std::unordered_map<std::string, CommandHandler>;

std::unordered_map<std::string, CommandHandler> InitCalculatorCommandHandlers();
CommandData ParseCommand(const std::string& line);
void Trim(std::string& str);
char FindOperation(const std::string& expr, size_t& opPos);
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

	handlers["var"] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {
		if (args.empty())
			throw std::invalid_argument("Var requires identifier");
		calc.Var(args[0]);
	};

	handlers["let"] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {
		if (args.size() < 2)
			throw std::invalid_argument("Let requires name and value");
		calc.Let(args[0], args[1]);
	};

	handlers["fn"] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char> op) {
		if (args.size() < 2)
			throw std::invalid_argument("Fn requires name and expression");

		if (args.size() == 2)
		{
			calc.Fn(args[0], args[1], "", operators::NONE);
		}
		else if (args.size() >= 3)
		{
			char operation = op.value_or(operators::NONE);
			calc.Fn(args[0], args[1], args[2], operation);
		}
	};

	handlers["print"] = [](Calculator& calc, const std::vector<std::string>& args, std::optional<char>) {
		if (args.empty())
		{
			throw std::invalid_argument("Print requires identifier");
		}
		calc.Print(args[0]);
	};

	handlers["printvars"] = [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) {
		calc.PrintVars();
	};

	handlers["printfns"] = [](Calculator& calc, const std::vector<std::string>&, std::optional<char>) {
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
		std::getline(ss, commandArgs);

	Trim(commandArgs);

	CommandData data{ commandStr, {}, std::nullopt };

	if (commandStr == command::VAR || commandStr == command::PRINT)
	{
		if (commandArgs.empty())
		{
			throw std::invalid_argument("Command requires identifier");
		}
		data.args.push_back(commandArgs);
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

		data.args.push_back(identifier);

		std::string expression = commandArgs.substr(eqPos + 1);
		Trim(expression);

		if (identifier.empty() || expression.empty())
		{
			throw std::invalid_argument("Command requires name and value/expression");
		}

		if (commandStr == command::LET)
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
	}
	return data;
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

void ExecuteCommand(Calculator& calculator, const CommandData& data, const Handlers& handlers)
{
	auto handlersIt = handlers.find(data.commandName);
	if (handlersIt = handlers.end())
	{
		throw std::invalid_argument("Unknown command: " + data.commandName);
	}

}
