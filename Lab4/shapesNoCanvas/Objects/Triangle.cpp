#include <cmath>
#include <format>
#include "Triangle.h"

Triangle::Triangle(Point v1, Point v2, Point v3, uint32_t outlineColor, uint32_t fillColor)
	: m_v1(std::move(v1))
	, m_v2(std::move(v2))
	, m_v3(std::move(v3))
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t Triangle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t Triangle::GetFillColor() const 
{
	return m_fillColor;
};

Point Triangle::GetVertex1() const 
{
	return m_v1;
};

Point Triangle::GetVertex2() const 
{
	return m_v2;
};

Point Triangle::GetVertex3() const 
{
	return m_v3;
};

double Triangle::Distance(const Point& p1, const Point& p2)
{
	double dx = p2.x - p1.x;
	double dy = p2.y - p1.y;
	return std::sqrt(dx * dx + dy * dy);
}

double Triangle::GetPerimeter() const
{
	double side1 = Distance(m_v1, m_v2);
	double side2 = Distance(m_v2, m_v3);
	double side3 = Distance(m_v3, m_v1);
	return side1 + side2 + side3;
}

double Triangle::GetArea() const
{
	double side1 = Distance(m_v1, m_v2);
	double side2 = Distance(m_v2, m_v3);
	double side3 = Distance(m_v3, m_v1);

	double s = GetPerimeter() / 2;
	return std::sqrt(s * (s - side1) * (s - side2) * (s - side3));
}

std::string Triangle::ToString() const
{
	return std::format("Triangle: v1=({}, {}), v2=({}, {}), v3=({}, {}), area={:.2f}, perimeter={:.2f}, outlineColor=#{:06x}, fillColor=#{:06x}",
		m_v1.x, m_v1.y,
		m_v2.x, m_v2.y,
		m_v3.x, m_v3.y,
		GetArea(),
		GetPerimeter(),
		m_outlineColor,
		m_fillColor);
}