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

void Circle::Draw(ICanvas& canvas) const
{
	canvas.FillCircle(m_center, m_radius, m_fillColor);
	canvas.DrawCircle(m_center, m_radius, m_outlineColor);
}
