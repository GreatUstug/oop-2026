#pragma once
#include "./IShape.h"
#include "./CPoint.h"
class CLineSegment : public IShape
{
public:
	CLineSegment(CPoint start, CPoint end, uint32_t outlineColor);
	uint32_t GetOutlineColor() const override;
	CPoint GetStartPoint() const;
	CPoint GetEndPoint() const;
	void Draw(ICanvas& canvas) const override;

private:
	CPoint m_start;
	CPoint m_end;
	uint32_t m_outlineColor;
};