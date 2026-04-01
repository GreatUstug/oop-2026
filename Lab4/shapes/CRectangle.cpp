#include "./CRectangle.h"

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