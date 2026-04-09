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


void CTriangle::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_v1, m_v2, m_outlineColor);
	canvas.DrawLine(m_v2, m_v3, m_outlineColor);
	canvas.DrawLine(m_v3, m_v1, m_outlineColor);

	canvas.FillPolygon({ m_v1, m_v2, m_v3 }, m_fillColor);
}