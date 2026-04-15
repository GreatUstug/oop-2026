#pragma once
#include "./ISolidShape.h"
#include "./Point.h"

class Circle : public ISolidShape
{
public:
	Circle(Point center, double radius, uint32_t outlineColor, uint32_t fillColor);
	uint32_t GetOutlineColor() const;
	uint32_t GetFillColor() const override;
	Point GetCenter() const;
	double GetRadius() const;
	void Draw(ICanvas& canvas) const override;

private:
	Point m_center;
	double m_radius;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
};
