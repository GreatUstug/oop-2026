#include "CTriangle.h"

uint32_t CTriangle::GetOutlineColor() const 
{
	return m_outlineColor;
};

uint32_t CTriangle::GetFillColor() const 
{
	return m_fillColor;
};

CPoint CTriangle::GetVertex1() const 
{
	return m_v1;
};

CPoint CTriangle::GetVertex2() const 
{
	return m_v2;
};

CPoint CTriangle::GetVertex3() const 
{
	return m_v3;
};