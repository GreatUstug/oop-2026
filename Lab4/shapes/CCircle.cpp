#include <numbers>
#include "CCircle.h"

uint32_t CCircle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t CCircle::GetFillColor() const 
{
	return m_fillColor;
};

CPoint CCircle::GetCenter() const 
{
	return m_center;
};

double CCircle::GetRadius() const 
{
	return m_radius;
};

double CCircle::GetArea() const 
{
	return std::numbers::pi * m_radius * m_radius;
};

double CCircle::GetPerimeter() const 
{
	return 2 * std::numbers::pi * m_radius;
};