#pragma once
#include "./ISolidShape.h"
#include "./CPoint.h"
#include "../ICanvas.h"
class CRectangle : public ISolidShape
{
public:
	CRectangle(CPoint leftTop, CPoint rightBottom, uint32_t outlineColor, uint32_t fillColor);
	double GetArea() const override;
	double GetPerimeter() const override;
	std::string ToString() const override;
	uint32_t GetOutlineColor() const override;
	uint32_t GetFillColor() const override;
	CPoint GetLeftTop() const;
	CPoint GetRightBottom() const;
	double GetWidth() const;
	double GetHeight() const;
	void Draw(ICanvas& canvas) const override;

private:
	CPoint m_leftTop;
	CPoint m_rightBottom;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
};
