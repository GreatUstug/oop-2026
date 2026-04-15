#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>
#include "../../shapes/Objects/CPoint.h"
#include "../../shapes/Objects/CLineSegment.h"
#include "../../shapes/Objects/CRectangle.h"
#include "../../shapes/Objects/CCircle.h"
#include "../../shapes/Objects/CTriangle.h"
#include "../../shapes/Objects/IShape.h"
#include "../../shapes/Canvas/ICanvas.h"

using namespace testing;

struct MockCanvas : public ICanvas
{
    MOCK_METHOD(void, DrawLine, (const CPoint& from, const CPoint& to, uint32_t lineColor), (override));
    MOCK_METHOD(void, FillPolygon, (const std::vector<CPoint>& points, uint32_t fillColor), (override));
    MOCK_METHOD(void, DrawCircle, (const CPoint& center, double radius, uint32_t lineColor), (override));
    MOCK_METHOD(void, FillCircle, (const CPoint& center, double radius, uint32_t fillColor), (override));
};

class LineSegmentFixture : public ::testing::Test
{
protected:
    LineSegmentFixture()
        : line(CPoint(0, 0), CPoint(20, 0), 0xFFFFFFFF)
    {
    }

    CLineSegment line;
};

TEST_F(LineSegmentFixture, Draw)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawLine(line.GetStartPoint(), line.GetEndPoint(), line.GetOutlineColor()))
        .Times(1);

    line.Draw(canvas);
}

class RectangleFixture : public ::testing::Test
{
protected:
    RectangleFixture()
        : rect(CPoint(0, 0), CPoint(10, -20), 0x0000001E, 0x00000005)
    {
    }

    CRectangle rect;
};

TEST_F(RectangleFixture, Draw)
{
    MockCanvas canvas;

    std::vector<CPoint> expectedPoints = {
        CPoint(0, 0),
        CPoint(10, 0),
        CPoint(10, -20),
        CPoint(0, -20)
    };

    EXPECT_CALL(canvas, FillPolygon(expectedPoints, rect.GetFillColor()))
        .Times(1);

    EXPECT_CALL(canvas, DrawLine(_, _, _))
        .Times(4);

    rect.Draw(canvas);
}

// ============================================================================
// Fixture для CCircle
// ============================================================================

class CircleFixture : public ::testing::Test
{
protected:
    CircleFixture()
        : circle(CPoint(0, 0), 20, 0x00000005, 0x0000000A)
    {
    }

    CCircle circle;
};

TEST_F(CircleFixture, Draw)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawCircle(circle.GetCenter(), circle.GetRadius(), circle.GetOutlineColor()))
        .Times(1);

    EXPECT_CALL(canvas, FillCircle(circle.GetCenter(), circle.GetRadius(), circle.GetFillColor()))
        .Times(1);

    circle.Draw(canvas);
}

// ============================================================================
// Fixture для CTriangle
// ============================================================================

class TriangleFixture : public ::testing::Test
{
protected:
    TriangleFixture()
        : triangle(CPoint(0, 0), CPoint(0, 10), CPoint(10, 0), 0x00000014, 0x00000005)
    {
    }

    CTriangle triangle;
};

TEST_F(TriangleFixture, Draw)
{
    MockCanvas canvas;

    std::vector<CPoint> expectedPoints = {
        triangle.GetVertex1(),
        triangle.GetVertex2(),
        triangle.GetVertex3()
    };

    EXPECT_CALL(canvas, FillPolygon(expectedPoints, triangle.GetFillColor()))
        .Times(1);

    EXPECT_CALL(canvas, DrawLine(_, _, _))
        .Times(3);

    triangle.Draw(canvas);
}

// ============================================================================
// Тесты полиморфизма (только рисование)
// ============================================================================

TEST(PolymorphismTest, DrawRectangleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(4);

    std::unique_ptr<IShape> shape = std::make_unique<CRectangle>(
        CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawCircleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawCircle(_, _, _)).Times(1);
    EXPECT_CALL(canvas, FillCircle(_, _, _)).Times(1);

    std::unique_ptr<IShape> shape = std::make_unique<CCircle>(
        CPoint(0, 0), 2.0, 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawTriangleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(3);

    std::unique_ptr<IShape> shape = std::make_unique<CTriangle>(
        CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawLineViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(1);

    std::unique_ptr<IShape> shape = std::make_unique<CLineSegment>(
        CPoint(0, 0), CPoint(5, 0), 0xFF0000);

    shape->Draw(canvas);
}

// ============================================================================
// Тест для DrawAllShapes
// ============================================================================

TEST(DrawAllShapesTest, DrawMultipleShapes)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(AtLeast(1));
    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(AtLeast(1));
    EXPECT_CALL(canvas, DrawCircle(_, _, _)).Times(1);
    EXPECT_CALL(canvas, FillCircle(_, _, _)).Times(1);

    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 2.0, 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<CLineSegment>(CPoint(0, 0), CPoint(5, 0), 0xFF0000));

    for (const auto& shape : shapes)
    {
        shape->Draw(canvas);
    }
}

// ============================================================================
// Тесты с проверкой конкретных параметров
// ============================================================================

TEST(DrawVerificationTest, RectangleDrawsCorrectLines)
{
    MockCanvas canvas;

    CRectangle rect(CPoint(100, 200), CPoint(300, 100), 0xFF0000, 0x00FF00);

    // Ожидаем заливку
    EXPECT_CALL(canvas, FillPolygon(_, rect.GetFillColor()))
        .Times(1);

    // Ожидаем 4 линии
    EXPECT_CALL(canvas, DrawLine(_, _, rect.GetOutlineColor()))
        .Times(4);

    rect.Draw(canvas);
}

TEST(DrawVerificationTest, CircleDrawsCorrectMethods)
{
    MockCanvas canvas;

    CCircle circle(CPoint(100, 100), 50.0, 0xFF0000, 0x00FF00);

    EXPECT_CALL(canvas, DrawCircle(circle.GetCenter(), circle.GetRadius(), circle.GetOutlineColor()))
        .Times(1);

    EXPECT_CALL(canvas, FillCircle(circle.GetCenter(), circle.GetRadius(), circle.GetFillColor()))
        .Times(1);

    circle.Draw(canvas);
}

TEST(DrawVerificationTest, TriangleDrawsCorrectLines)
{
    MockCanvas canvas;

    CTriangle tri(CPoint(100, 100), CPoint(200, 100), CPoint(150, 200), 0xFF0000, 0x00FF00);

    EXPECT_CALL(canvas, FillPolygon(_, tri.GetFillColor()))
        .Times(1);

    EXPECT_CALL(canvas, DrawLine(_, _, tri.GetOutlineColor()))
        .Times(3);

    tri.Draw(canvas);
}

// ============================================================================
// Main функция
// ============================================================================

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}