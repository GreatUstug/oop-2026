#include <numbers>
#include <format>
#include "CCircle.h"

CCircle::CCircle(CPoint center, double radius, uint32_t outlineColor, uint32_t fillColor)
	: m_center(std::move(center))
	, m_radius(radius)
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t CCircle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t CCircle::GetFillColor() const 
{
	return m_fillColor;
};

CPoint CCircle::GetCenter() const 
{
	return m_center;
};

double CCircle::GetRadius() const 
{
	return m_radius;
};

double CCircle::GetArea() const 
{
	return std::numbers::pi * m_radius * m_radius;
};

double CCircle::GetPerimeter() const 
{
	return 2 * std::numbers::pi * m_radius;
};

std::string CCircle::ToString() const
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

void CCircle::Draw(ICanvas& canvas) const
{
	canvas.FillCircle(m_center, m_radius, m_fillColor);
	canvas.DrawCircle(m_center, m_radius, m_outlineColor);
}
