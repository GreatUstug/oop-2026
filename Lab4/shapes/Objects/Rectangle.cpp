#include <format>
#include <vector>
#include "./Rectangle.h"

Rectangle::Rectangle(Point leftTop, Point rightBottom, uint32_t outlineColor, uint32_t fillColor)
	: m_leftTop(std::move(leftTop))
	, m_rightBottom(std::move(rightBottom))
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t Rectangle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t Rectangle::GetFillColor() const 
{
	return m_fillColor;
};

Point Rectangle::GetLeftTop() const 
{

	return m_leftTop;
};

Point Rectangle::GetRightBottom() const 
{
	return m_rightBottom;
};

double Rectangle::GetWidth() const 
{
	return m_rightBottom.x - m_leftTop.x;
};

double Rectangle::GetHeight() const 
{
	return m_leftTop.y - m_rightBottom.y;
};


void Rectangle::Draw(ICanvas& canvas) const
{
	canvas.DrawLine(m_leftTop, Point(m_rightBottom.x, m_leftTop.y), m_outlineColor);
	canvas.DrawLine(Point(m_rightBottom.x, m_leftTop.y), m_rightBottom, m_outlineColor);
	canvas.DrawLine(m_rightBottom, Point(m_leftTop.x, m_rightBottom.y), m_outlineColor);
	canvas.DrawLine(Point(m_leftTop.x, m_rightBottom.y), m_leftTop, m_outlineColor);

	std::vector<Point> points = {
		m_leftTop,
		Point(m_rightBottom.x, m_leftTop.y),
		m_rightBottom,
		Point(m_leftTop.x, m_rightBottom.y)
	};
	canvas.FillPolygon(points, m_fillColor);
}