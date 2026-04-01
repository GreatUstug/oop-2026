#include <cmath>
#include "CLineSegment.h"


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
