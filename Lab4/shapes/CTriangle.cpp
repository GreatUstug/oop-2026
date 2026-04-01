#include <cmath>
#include "CTriangle.h"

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