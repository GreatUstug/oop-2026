#pragma once
#include <string>
#include "../Canvas/ICanvasDrawable.h"

class IShape : public ICanvasDrawable
{
public:
	virtual ~IShape() = default;
	//зачем виртуальный деструктор
	virtual uint32_t GetOutlineColor() const = 0;
};