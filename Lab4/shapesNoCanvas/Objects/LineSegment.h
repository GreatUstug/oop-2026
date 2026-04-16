#pragma once
#include "./IShape.h"
#include "./Point.h"

class LineSegment : public IShape
{
public:
	LineSegment(Point start, Point end, uint32_t outlineColor);
	double GetArea() const override;
	double GetPerimeter() const override;
	std::string ToString() const override;
	uint32_t GetOutlineColor() const override;
	Point GetStartPoint() const;
	Point GetEndPoint() const;

private:
	Point m_start;
	Point m_end;
	uint32_t m_outlineColor;
};