// MockCanvas.h
#pragma once
#include "../../shapes/ICanvas.h"
#include <gmock/gmock.h>
#include <vector>
#include <string>

struct DrawCommand
{
    std::string type;  // "line", "polygon", "circle", "fillCircle"
    CPoint from;
    CPoint to;
    std::vector<CPoint> points;
    CPoint center;
    double radius;
    uint32_t color;

    bool operator==(const DrawCommand& other) const;
};

class MockCanvas : public ICanvas
{
public:
    MOCK_METHOD(void, DrawLine, (const CPoint& from, const CPoint& to, uint32_t lineColor), (override));
    MOCK_METHOD(void, FillPolygon, (const std::vector<CPoint>& points, uint32_t fillColor), (override));
    MOCK_METHOD(void, DrawCircle, (const CPoint& center, double radius, uint32_t lineColor), (override));
    MOCK_METHOD(void, FillCircle, (const CPoint& center, double radius, uint32_t fillColor), (override));
};