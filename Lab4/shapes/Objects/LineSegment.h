#pragma once
#include "./IShape.h"
#include "./Point.h"
class LineSegment : public IShape
{
public:
	LineSegment(Point start, Point end, uint32_t outlineColor);
	uint32_t GetOutlineColor() const override;
	Point GetStartPoint() const;
	Point GetEndPoint() const;
	void Draw(ICanvas& canvas) const override;

private:
	Point m_start;
	Point m_end;
	uint32_t m_outlineColor;
};