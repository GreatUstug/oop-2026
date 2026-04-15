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


void Triangle::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_v1, m_v2, m_outlineColor);
	canvas.DrawLine(m_v2, m_v3, m_outlineColor);
	canvas.DrawLine(m_v3, m_v1, m_outlineColor);

	canvas.FillPolygon({ m_v1, m_v2, m_v3 }, m_fillColor);
}