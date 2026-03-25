//#include "Calculator.h"
//#include <iomanip>
//#include <iostream>
//#include <sstream>
//#include <string>
//
//void ProcessCommand(Calculator& calc, const std::string& line)
//{
//	if (line.empty())
//		return;
//
//	std::istringstream iss(line);
//	std::string command;
//	iss >> command;
//
//	try
//	{
//		if (command == "var")
//		{
//			std::string name;
//			iss >> name;
//
//			std::string extra;
//			if (iss >> extra)
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			if (name.empty())
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			calc.Var(name);
//		}
//		else if (command == "let")
//		{
//			std::string name, eq, value;
//			iss >> name >> eq >> value;
//
//			std::string extra;
//			if (iss >> extra)
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			if (name.empty() || eq != "=" || value.empty())
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			calc.Let(name, value);
//		}
//		else if (command == "print")
//		{
//			std::string name;
//			iss >> name;
//
//			std::string extra;
//			if (iss >> extra)
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			if (name.empty())
//			{
//				throw std::runtime_error("Invalid usage");
//			}
//
//			double value = calc.Print(name);
//			if (std::isnan(value))
//			{
//				std::cout << "nan" << std::endl;
//			}
//			else
//			{
//				std::cout << std::fixed << std::setprecision(2) << value << std::endl;
//			}
//		}
//		else
//		{
//			throw std::runtime_error("Unknown command");
//		}
//	}
//	catch (const std::exception& e)
//	{
//		std::cout << e.what() << std::endl;
//	}
//}
//
//void CalculatorCommandsHandler(Calculator& calc)
//{
//	std::string line;
//	while (std::getline(std::cin, line))
//	{
//		ProcessCommand(calc, line);
//	}
//}