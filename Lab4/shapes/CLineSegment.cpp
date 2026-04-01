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
