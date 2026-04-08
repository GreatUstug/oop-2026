#include <format>
#include <vector>
#include "./CRectangle.h"

CRectangle::CRectangle(CPoint leftTop, CPoint rightBottom, uint32_t outlineColor, uint32_t fillColor)
	: m_leftTop(std::move(leftTop))
	, m_rightBottom(std::move(rightBottom))
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
{
}

uint32_t CRectangle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t CRectangle::GetFillColor() const 
{
	return m_fillColor;
};

CPoint CRectangle::GetLeftTop() const 
{

	return m_leftTop;
};

CPoint CRectangle::GetRightBottom() const 
{
	return m_rightBottom;
};

double CRectangle::GetWidth() const 
{
	return m_rightBottom.x - m_leftTop.x;
};

double CRectangle::GetHeight() const 
{
	return m_leftTop.y - m_rightBottom.y;
};

double CRectangle::GetArea() const 
{
	return GetWidth() * GetHeight();
};

double CRectangle::GetPerimeter() const 
{
	return 2 * (GetWidth() + GetHeight());
};

std::string CRectangle::ToString() const
{
	return std::format("Rectangle: leftTop=({}, {}), rightBottom=({}, {}), width={:.2f}, height={:.2f}, area={:.2f}, perimeter={:.2f}, outlineColor=#{:06x}, fillColor=#{:06x}",
		m_leftTop.x, m_leftTop.y,
		m_rightBottom.x, m_rightBottom.y,
		GetWidth(),
		GetHeight(),
		GetArea(),
		GetPerimeter(),
		m_outlineColor,
		m_fillColor);
}

void CRectangle::Draw(ICanvas& canvas) const
{
	// Рисуем контур (4 линии)
	canvas.DrawLine(m_leftTop, CPoint(m_rightBottom.x, m_leftTop.y), m_outlineColor);
	canvas.DrawLine(CPoint(m_rightBottom.x, m_leftTop.y), m_rightBottom, m_outlineColor);
	canvas.DrawLine(m_rightBottom, CPoint(m_leftTop.x, m_rightBottom.y), m_outlineColor);
	canvas.DrawLine(CPoint(m_leftTop.x, m_rightBottom.y), m_leftTop, m_outlineColor);

	// Заливка (полигон из 4 точек)
	std::vector<CPoint> points = {
		m_leftTop,
		CPoint(m_rightBottom.x, m_leftTop.y),
		m_rightBottom,
		CPoint(m_leftTop.x, m_rightBottom.y)
	};
	canvas.FillPolygon(points, m_fillColor);
}