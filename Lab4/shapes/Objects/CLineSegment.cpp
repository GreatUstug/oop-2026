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

void CLineSegment::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_start, m_end, m_outlineColor);
}
