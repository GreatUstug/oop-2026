#pragma once
#include <string>
#include "../ICanvas.h"

class IShape
{
public:
	virtual ~IShape() = default;
	virtual double GetArea() const = 0;
	virtual double GetPerimeter() const = 0;
	virtual std::string ToString() const = 0;
	virtual uint32_t GetOutlineColor() const = 0;
	virtual void Draw(ICanvas& canvas) const = 0;
};