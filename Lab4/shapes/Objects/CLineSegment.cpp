#include <cmath>
#include <format>
#include "CLineSegment.h"

CLineSegment::CLineSegment(CPoint start, CPoint end, uint32_t outlineColor)
	: m_start(std::move(start))
	, m_end(std::move(end))
	, m_outlineColor(outlineColor)
{
}

CPoint CLineSegment::GetStartPoint() const
{
	return m_start;
}

CPoint CLineSegment::GetEndPoint() const 
{
	return m_end;
}

uint32_t CLineSegment::GetOutlineColor() const 
{
	return m_outlineColor;
}

double CLineSegment::GetArea() const 
{
	return 0;
};

double CLineSegment::GetPerimeter() const 
{
	double dx = m_end.x - m_start.x; 
	double dy = m_end.y - m_start.y;
	return std::sqrt(dx * dx + dy * dy);
};

std::string CLineSegment::ToString() const
{
	return std::format("LineSegment: start=({}, {}), end=({}, {}), length={:.2f}, outlineColor=#{:06x}",
		m_start.x,
		m_start.y,
		m_end.x,
		m_end.y,
		GetPerimeter(),
		m_outlineColor);
}

void CLineSegment::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_start, m_end, m_outlineColor);
}
