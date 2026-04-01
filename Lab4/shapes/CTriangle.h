#pragma once
#include "./ISolidShape.h"
#include "./CPoint.h"

class CTriangle : public ISolidShape
{
public:
	CTriangle(CPoint v1, CPoint v2, CPoint v3, uint32_t outlineColor, uint32_t fillColor)
		: m_v1(std::move(v1))
		, m_v2(std::move(v2))
		, m_v3(std::move(v3))
		, m_outlineColor(outlineColor)
		, m_fillColor(fillColor)
	{
	}

	double GetArea() const override;
	double GetPerimeter() const override;
	std::string ToString() const override;
	uint32_t GetOutlineColor() const override;
	uint32_t GetFillColor() const override;
	CPoint GetVertex1() const;
	CPoint GetVertex2() const;
	CPoint GetVertex3() const;

private:
	static double Distance(const CPoint& p1, const CPoint& p2);
	CPoint m_v1;
	CPoint m_v2;
	CPoint m_v3;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
};