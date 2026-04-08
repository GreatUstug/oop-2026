#pragma once
#include <vector>
#include "ICanvas.h"

class ICanvas
{
public:
	virtual void Draw(ICanvas& canvas) const = 0;
};

