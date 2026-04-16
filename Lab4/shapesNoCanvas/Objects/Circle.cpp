#include <numbers>
#include <format>
#include "Circle.h"

Circle::Circle(Point center, double radius, uint32_t outlineColor, uint32_t fillColor)
	: m_center(std::move(center))
	, m_radius(radius)
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t Circle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t Circle::GetFillColor() const 
{
	return m_fillColor;
};

Point Circle::GetCenter() const 
{
	return m_center;
};

double Circle::GetRadius() const 
{
	return m_radius;
};

double Circle::GetArea() const 
{
	return std::numbers::pi * m_radius * m_radius;
};

double Circle::GetPerimeter() const 
{
	return 2 * std::numbers::pi * m_radius;
};

std::string Circle::ToString() const
{
	return std::format("Circle: center=({}, {}), radius={:.2f}, area={:.2f}, perimeter={:.2f}, outlineColor=#{:06x}, fillColor=#{:06x}",
		m_center.x,
		m_center.y,
		m_radius,
		GetArea(),
		GetPerimeter(),
		m_outlineColor,
		m_fillColor);
}

