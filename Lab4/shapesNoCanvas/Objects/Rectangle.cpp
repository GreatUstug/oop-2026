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

double Rectangle::GetArea() const 
{
	return GetWidth() * GetHeight();
};

double Rectangle::GetPerimeter() const 
{
	return 2 * (GetWidth() + GetHeight());
};

std::string Rectangle::ToString() const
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