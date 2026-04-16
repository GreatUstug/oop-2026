#pragma once

#include <gmock/gmock.h>
#include <vector>
#include "../../shapes/Canvas/ICanvas.h"
#include "../../shapes/Objects/Point.h"

class MockCanvas : public ICanvas
{
public:
    // Используем старый синтаксис MOCK_METHOD{N}
    MOCK_METHOD3(DrawLine, void(const CPoint& from, const CPoint& to, uint32_t lineColor));
    MOCK_METHOD2(FillPolygon, void(const std::vector<CPoint>& points, uint32_t fillColor));
    MOCK_METHOD3(DrawCircle, void(const CPoint& center, double radius, uint32_t lineColor));
    MOCK_METHOD3(FillCircle, void(const CPoint& center, double radius, uint32_t fillColor));
};