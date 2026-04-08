#include <cmath>
#include <format>
#include "CTriangle.h"

CTriangle::CTriangle(CPoint v1, CPoint v2, CPoint v3, uint32_t outlineColor, uint32_t fillColor)
	: m_v1(std::move(v1))
	, m_v2(std::move(v2))
	, m_v3(std::move(v3))
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t CTriangle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t CTriangle::GetFillColor() const 
{
	return m_fillColor;
};

CPoint CTriangle::GetVertex1() const 
{
	return m_v1;
};

CPoint CTriangle::GetVertex2() const 
{
	return m_v2;
};

CPoint CTriangle::GetVertex3() const 
{
	return m_v3;
};

double CTriangle::Distance(const CPoint& p1, const CPoint& p2)
{
	double dx = p2.x - p1.x;
	double dy = p2.y - p1.y;
	return std::sqrt(dx * dx + dy * dy);
}

double CTriangle::GetPerimeter() const
{
	double side1 = Distance(m_v1, m_v2);
	double side2 = Distance(m_v2, m_v3);
	double side3 = Distance(m_v3, m_v1);
	return side1 + side2 + side3;
}

double CTriangle::GetArea() const
{
	double side1 = Distance(m_v1, m_v2);
	double side2 = Distance(m_v2, m_v3);
	double side3 = Distance(m_v3, m_v1);

	double s = GetPerimeter() / 2;
	return std::sqrt(s * (s - side1) * (s - side2) * (s - side3));
}

std::string CTriangle::ToString() const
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

void CTriangle::Draw(ICanvas& canvas) const
{
	// Контур
	canvas.DrawLine(m_v1, m_v2, m_outlineColor);
	canvas.DrawLine(m_v2, m_v3, m_outlineColor);
	canvas.DrawLine(m_v3, m_v1, m_outlineColor);

	// Заливка
	canvas.FillPolygon({ m_v1, m_v2, m_v3 }, m_fillColor);
}