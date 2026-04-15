#include "Canvas.h"
#include <cmath>

Canvas::Canvas(int width, int height, const std::string& title)
	: m_window(std::make_unique<sf::RenderWindow>(
		  sf::VideoMode({ (unsigned int)width, (unsigned int)height }),
		  title))
{
}

Canvas::~Canvas()
{
	if (m_window && m_window->isOpen())
	{
		m_window->close();
	}
}

sf::Color Canvas::ToSfmlColor(uint32_t color) const
{
	uint8_t r = (color >> 16) & 0xFF;
	uint8_t g = (color >> 8) & 0xFF;
	uint8_t b = color & 0xFF;
	return sf::Color(r, g, b);
}

void Canvas::DrawLine(const Point& from, const Point& to, uint32_t lineColor)
{
	double dx = to.x - from.x;
	double dy = to.y - from.y;

	double length = std::sqrt(dx * dx + dy * dy);

	auto line = std::make_unique<sf::RectangleShape>(
		sf::Vector2f((float)length, DEFAULT_THICKNESS));

	line->setPosition({ (float)from.x, (float)from.y });

	line->setRotation(sf::radians(std::atan2(dy, dx)));

	line->setFillColor(ToSfmlColor(lineColor));

	m_shapes.push_back(std::move(line));
}

void Canvas::FillPolygon(const std::vector<Point>& points, uint32_t fillColor)
{
	if (points.size() < 3)
	{
		return;
	}
	
	auto polygon = std::make_unique<sf::ConvexShape>(points.size());

	for (size_t i = 0; i < points.size(); ++i)
	{
		polygon->setPoint(i, sf::Vector2f((float)points[i].x, (float)points[i].y));
	}

	polygon->setFillColor(ToSfmlColor(fillColor));

	m_shapes.push_back(std::move(polygon));
}

void Canvas::DrawCircle(const Point& center, double radius, uint32_t lineColor)
{
	auto circle = std::make_unique<sf::CircleShape>((float)radius);

	circle->setPosition({ (float)(center.x - radius),
		(float)(center.y - radius) });

	circle->setFillColor(sf::Color::Transparent);

	circle->setOutlineThickness(DEFAULT_THICKNESS);

	circle->setOutlineColor(ToSfmlColor(lineColor));

	m_shapes.push_back(std::move(circle));
}

void Canvas::FillCircle(const Point& center, double radius, uint32_t fillColor)
{
	auto circle = std::make_unique<sf::CircleShape>((float)radius);

	circle->setPosition({ (float)(center.x - radius),
		(float)(center.y - radius) });

	circle->setFillColor(ToSfmlColor(fillColor));

	m_shapes.push_back(std::move(circle));
}

void Canvas::Display()
{
	m_window->clear(sf::Color::White);

	for (const auto& shape : m_shapes)
	{
		m_window->draw(*shape);
	}

	m_window->display();
}

void Canvas::WaitForClose()
{
	while (m_window->isOpen())
	{
		while (const std::optional event = m_window->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				m_window->close();
			}
		}
	}
}