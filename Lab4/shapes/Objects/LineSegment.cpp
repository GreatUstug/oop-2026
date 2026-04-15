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

void LineSegment::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_start, m_end, m_outlineColor);
}
