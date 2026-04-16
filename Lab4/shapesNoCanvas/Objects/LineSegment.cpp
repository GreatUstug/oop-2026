#include <cmath>
#include <format>
#include "LineSegment.h"

LineSegment::LineSegment(Point start, Point end, uint32_t outlineColor)
	: m_start(std::move(start))
	, m_end(std::move(end))
	, m_outlineColor(outlineColor)
{
}

Point LineSegment::GetStartPoint() const
{
	return m_start;
}

Point LineSegment::GetEndPoint() const 
{
	return m_end;
}

uint32_t LineSegment::GetOutlineColor() const 
{
	return m_outlineColor;
}

double LineSegment::GetArea() const 
{
	return 0;
};

double LineSegment::GetPerimeter() const 
{
	double dx = m_end.x - m_start.x; 
	double dy = m_end.y - m_start.y;
	return std::sqrt(dx * dx + dy * dy);
};

std::string LineSegment::ToString() const
{
	return std::format("LineSegment: start=({}, {}), end=({}, {}), length={:.2f}, outlineColor=#{:06x}",
		m_start.x,
		m_start.y,
		m_end.x,
		m_end.y,
		GetPerimeter(),
		m_outlineColor);
}
