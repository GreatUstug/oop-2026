#include "CarCommandsHandler.h"
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

const std::string INFO = "Info";
const std::string ENGINE_ON = "EngineOn";
const std::string ENGINE_OFF = "EngineOff";
const std::string SET_GEAR = "SetGear";
const std::string SET_SPEED = "SetSpeed";

enum class Command
{
	Info,
	EngineOn,
	EngineOff,
	SetGear,
	SetSpeed,
	Unknown
};

struct CommandData
{
	Command command;
	std::optional<int> argument;
};

CommandData ReadCommand(const std::string& line);
Command StringToCommand(const std::string& str);
std::optional<int> ParseArgument(const std::string& str);
std::string PerformCommand(Car& car, const CommandData& cmd);
std::string CreateInfoMessage(Car& car);

void CarCommandsHandler(Car& car)
{
	std::string line;
	while (std::getline(std::cin, line))
	{
		try
		{
			auto cmd = ReadCommand(line);
			std::cout << PerformCommand(car, cmd);
		}
		catch (const std::exception& e)
		{
			std::cout << e.what() << std::endl;
		}
	}
}

CommandData ReadCommand(const std::string& line)
{
	std::istringstream iss(line);
	std::string commandStr;
	iss >> commandStr;

	auto command = StringToCommand(commandStr);

	if (command == Command::Unknown)
	{
		throw std::invalid_argument("Unknown command");
	}

	switch (command)
	{
	case Command::Info:
	case Command::EngineOn:
	case Command::EngineOff:
		return { command, std::nullopt }; 

	case Command::SetGear:
	case Command::SetSpeed: {
		std::string argumentStr;
		if (!(iss >> argumentStr))
		{
			throw std::invalid_argument("Missing argument for command");
		}

		auto argument = ParseArgument(argumentStr);
		if (!argument.has_value())
		{
			throw std::invalid_argument("Invalid command argument");
		}

		return { command, argument };
	}

	default:
		throw std::invalid_argument("Unhandled command");
	}
}

Command StringToCommand(const std::string& str)
{
	if (str == INFO)
		return Command::Info;
	if (str == ENGINE_ON)
		return Command::EngineOn;
	if (str == ENGINE_OFF)
		return Command::EngineOff;
	if (str == SET_GEAR)
		return Command::SetGear;
	if (str == SET_SPEED)
		return Command::SetSpeed;
	return Command::Unknown;
}

std::optional<int> ParseArgument(const std::string& str)
{
	try
	{
		size_t pos;
		int value = std::stoi(str, &pos);

		if (pos != str.length())
		{
			return std::nullopt;
		}

		return value;
	}
	catch (const std::exception&)
	{
		return std::nullopt;
	}
}

std::string PerformCommand(Car& car, const CommandData& cmd)
{
	switch (cmd.command)
	{
	case Command::Info:
		return CreateInfoMessage(car);

	case Command::EngineOn:
		car.TurnOnEngine();
		break;

	case Command::EngineOff:
		car.TurnOffEngine();
		break;

	case Command::SetGear:
		if (!cmd.argument.has_value())
		{
			throw std::invalid_argument("Gear value is required");
		}
		car.SetGear(cmd.argument.value());
		break;

	case Command::SetSpeed:
		if (!cmd.argument.has_value())
		{
			throw std::invalid_argument("Speed value is required");
		}
		car.SetSpeed(cmd.argument.value());
		break;

	default:
		throw std::invalid_argument("Unhandled command");
	}

	return std::string();
}

std::string CreateInfoMessage(Car& car)
{
	std::string message = "Engine: ";
	message += (car.IsTurnedOn() ? "On\n" : "Off\n");
	message += "Direction: " + car.GetDirection() + '\n';
	message += "Speed: " + std::to_string(car.GetSpeed()) + '\n';
	message += "Gear: " + std::to_string(car.GetGear()) + '\n';
	return message;
}