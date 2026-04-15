#pragma once
#include "./ISolidShape.h"
#include "./Point.h"

class Triangle : public ISolidShape
{
public:
	Triangle(Point v1, Point v2, Point v3, uint32_t outlineColor, uint32_t fillColor);
	uint32_t GetOutlineColor() const override;
	uint32_t GetFillColor() const override;
	Point GetVertex1() const;
	Point GetVertex2() const;
	Point GetVertex3() const;
	void Draw(ICanvas& canvas) const override;

private:
	static double Distance(const Point& p1, const Point& p2);
	Point m_v1;
	Point m_v2;
	Point m_v3;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
};