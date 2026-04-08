#include <iostream>
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include <functional>
#include <unordered_map>
#include "./Objects/IShape.h"
#include "./Objects/CPoint.h"
#include "./Objects/CLineSegment.h"
#include "./Objects/CRectangle.h"
#include "./Objects/CCircle.h"
#include "./Objects/CTriangle.h"
#include "./Objects/ISolidShape.h"
#include "./ShapesHandler.h"


 // TODO: переделать способ обработки прямоугольника(опционально). 
 // код рабочий, но наверное стоит подавать потоки на ввод,
 // то есть прокинуть в каждую из функций ввода и вывода поток. опционально.
namespace shapes 
{
	const std::string LINE = "line";
	const std::string CIRCLE = "circle";
	const std::string RECTANGLE = "rectangle";
	const std::string TRIANGLE = "triangle";
}

struct ShapeData
{
	std::string shapeName;
	std::vector<std::string> args;
};

using ShapeHandler = std::function<std::unique_ptr<IShape>(const std::vector<std::string>&)>;
using Handlers = std::unordered_map<std::string, ShapeHandler>;
using Shapes = std::vector<std::unique_ptr<IShape>>;

Handlers InitShapeHandlers();
std::unique_ptr<IShape> ReadShape(const std::string& line, const Handlers& handlers);
ShapeData ParseShapeCommand(const std::string& line);
double ParseDouble(const std::string& str);
uint32_t ParseColor(const std::string& colorStr);
void PrintResults(const Shapes& shapes);
void PrintMaxAreaShape(const Shapes& shapes);
void PrintMinPerimetrShape(const Shapes& shapes);
void PrintShapeInfo(const IShape* shape, const std::string& title);

void ShapesHandler() 
{
	Handlers handlers = InitShapeHandlers();
	Shapes shapes;
	std::string line;
	
	while (std::getline(std::cin, line))
	{
		try
		{
			auto shape = ReadShape(line, handlers);
			shapes.push_back(std::move(shape));
		}
		catch (const std::exception& error)
		{
			std::cout << error.what() << std::endl;
		}
	}
	PrintResults(shapes);
}

Handlers InitShapeHandlers()
{
	Handlers handlers;

	// RECTANGLE: x y width height outlineColor fillColor
	// Всего аргументов после имени фигуры: 6
	handlers[shapes::RECTANGLE] = [](const std::vector<std::string>& args) -> std::unique_ptr<IShape> {
		if (args.size() != 6)
		{
			throw std::invalid_argument("Rectangle requires 6 args: x y width height outlineColor fillColor");
		}
		double x = ParseDouble(args[0]);
		double y = ParseDouble(args[1]);
		double width = ParseDouble(args[2]);
		double height = ParseDouble(args[3]);

		if (width <= 0 || height <= 0)
		{
			throw std::invalid_argument("Rectangle width and height must be positive");
		}

		uint32_t outlineColor = ParseColor(args[4]);
		uint32_t fillColor = ParseColor(args[5]);

		// Создаем две точки для конструктора CRectangle
		CPoint leftTop(x, y);
		CPoint rightBottom(x + width, y - height);

		return std::make_unique<CRectangle>(leftTop, rightBottom, outlineColor, fillColor);
	};

	// TRIANGLE: x1 y1 x2 y2 x3 y3 outlineColor fillColor
	// Всего аргументов после имени фигуры: 8
	handlers[shapes::TRIANGLE] = [](const std::vector<std::string>& args) -> std::unique_ptr<IShape> {
		if (args.size() != 8)
		{
			throw std::invalid_argument("Triangle requires 8 args: x1 y1 x2 y2 x3 y3 outlineColor fillColor");
		}
		double x1 = ParseDouble(args[0]);
		double y1 = ParseDouble(args[1]);
		double x2 = ParseDouble(args[2]);
		double y2 = ParseDouble(args[3]);
		double x3 = ParseDouble(args[4]);
		double y3 = ParseDouble(args[5]);

		uint32_t outlineColor = ParseColor(args[6]);
		uint32_t fillColor = ParseColor(args[7]);

		return std::make_unique<CTriangle>(
			CPoint(x1, y1), CPoint(x2, y2), CPoint(x3, y3),
			outlineColor, fillColor);
	};

	// CIRCLE: x y radius outlineColor fillColor
	// Всего аргументов после имени фигуры: 5
	handlers[shapes::CIRCLE] = [](const std::vector<std::string>& args) -> std::unique_ptr<IShape> {
		if (args.size() != 5)
		{
			throw std::invalid_argument("Circle requires 5 args: x y radius outlineColor fillColor");
		}
		double x = ParseDouble(args[0]);
		double y = ParseDouble(args[1]);
		double radius = ParseDouble(args[2]);

		if (radius <= 0)
		{
			throw std::invalid_argument("Circle radius must be positive");
		}

		uint32_t outlineColor = ParseColor(args[3]);
		uint32_t fillColor = ParseColor(args[4]);

		return std::make_unique<CCircle>(CPoint(x, y), radius, outlineColor, fillColor);
	};

	// LINE: x1 y1 x2 y2 outlineColor
	// Всего аргументов после имени фигуры: 5
	handlers[shapes::LINE] = [](const std::vector<std::string>& args) -> std::unique_ptr<IShape> {
		if (args.size() != 5)
		{
			throw std::invalid_argument("Line requires 5 args: x1 y1 x2 y2 outlineColor");
		}
		double x1 = ParseDouble(args[0]);
		double y1 = ParseDouble(args[1]);
		double x2 = ParseDouble(args[2]);
		double y2 = ParseDouble(args[3]);

		uint32_t outlineColor = ParseColor(args[4]);

		return std::make_unique<CLineSegment>(
			CPoint(x1, y1), CPoint(x2, y2), outlineColor);
	};

	return handlers;
}

double ParseDouble(const std::string& str)
{
	try
	{
		double value = std::stod(str);
		return value;
	}
	catch (const std::invalid_argument&)
	{
		throw std::invalid_argument("Invalid argument: " + str);
	}
}

uint32_t ParseColor(const std::string& colorStr)
{
	if (colorStr.empty() || colorStr.size() != 6)
	{
		throw std::invalid_argument("Invalid color format: " + colorStr);
	}

	for (char c : colorStr)
	{
		if (!std::isxdigit(c))
		{
			throw std::invalid_argument("Invalid hex character in color: " + colorStr);
		}
	}

	uint32_t color;
	std::istringstream iss(colorStr);
	iss >> std::hex >> color;
	return color;
}

std::unique_ptr<IShape> ReadShape(const std::string& line, const Handlers& handlers)
{
	ShapeData shape = ParseShapeCommand(line);

	auto it = handlers.find(shape.shapeName);
	if (it == handlers.end())
	{
		throw std::invalid_argument("Unknown shape: " + shape.shapeName);
	}

	return it->second(shape.args);
}

ShapeData ParseShapeCommand(const std::string& line)
{
	std::istringstream iss(line);
	std::string shapeName;
	iss >> shapeName;

	if (shapeName.empty())
	{
		throw std::invalid_argument("Empty command");
	}

	ShapeData data;
	data.shapeName = shapeName;

	std::string arg;
	while (iss >> arg)
	{
		data.args.push_back(arg);
	}

	return data;
}

void PrintResults(const Shapes& shapes) 
{
	if (shapes.empty())
	{
		std::cout << "No shapes. Max Area and Min Perimetr are undefined";
		return;
	}
	PrintMaxAreaShape(shapes);
	PrintMinPerimetrShape(shapes);
}

void PrintMaxAreaShape(const Shapes& shapes) 
{
	auto maxAreaIt = std::max_element(shapes.begin(), shapes.end(),
		[](const auto& a, const auto& b) {
			return a->GetArea() < b->GetArea();
		});
	if (maxAreaIt != shapes.end())
	{
		PrintShapeInfo(maxAreaIt->get(), "Shape with MAXIMUM AREA");
	}
}

void PrintMinPerimetrShape(const Shapes& shapes) 
{
	auto minPerimeterIt = std::min_element(shapes.begin(), shapes.end(),
		[](const auto& a, const auto& b) {
			return a->GetPerimeter() < b->GetPerimeter();
		});
	if (minPerimeterIt != shapes.end())
	{
		PrintShapeInfo(minPerimeterIt->get(), "Shape with MINIMUM PERIMETER");
	}
}

void PrintShapeInfo(const IShape* shape, const std::string& title)
{
	if (!shape)
	{
		return;
	}

	std::cout << "\n" << title << ":" << std::endl;
	std::cout << shape->ToString() << std::endl;
}