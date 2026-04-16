#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>

// Пути к вашим классам фигур
#include "../../shapes/Objects/Point.h"
#include "../../shapes/Objects/LineSegment.h"
#include "../../shapes/Objects/Rectangle.h"
#include "../../shapes/Objects/Circle.h"
#include "../../shapes/Objects/Triangle.h"
#include "../../shapes/Objects/IShape.h"

#include "MockCanvas.h"

using namespace testing;

// ============================================================================
// Матчеры для сравнения точек (опционально, для красивых проверок)
// ============================================================================

MATCHER_P2(PointEq, x, y, "point equals (" + std::to_string(x) + ", " + std::to_string(y) + ")")
{
    return arg.x == x && arg.y == y;
}

MATCHER_P(PointMatcher, expected, "point matches")
{
    return arg.x == expected.x && arg.y == expected.y;
}

// Матчер для сравнения векторов точек
MATCHER_P(PointsVectorEq, expected, "vector of points matches")
{
    if (arg.size() != expected.size()) return false;
    for (size_t i = 0; i < arg.size(); ++i)
    {
        if (arg[i].x != expected[i].x || arg[i].y != expected[i].y)
            return false;
    }
    return true;
}

// ============================================================================
// Fixture для LineSegment
// ============================================================================

class LineSegmentFixture : public ::testing::Test
{
protected:
    LineSegmentFixture()
        : line(Point(0, 0), Point(20, 0), 0xFFFFFFFF)
    {
    }

    LineSegment line;
};

TEST_F(LineSegmentFixture, Draw)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawLine(line.GetStartPoint(), line.GetEndPoint(), line.GetOutlineColor()))
        .Times(1);

    line.Draw(canvas);
}

TEST_F(LineSegmentFixture, GetProperties)
{
    EXPECT_EQ(line.GetStartPoint().x, 0);
    EXPECT_EQ(line.GetStartPoint().y, 0);
    EXPECT_EQ(line.GetEndPoint().x, 20);
    EXPECT_EQ(line.GetEndPoint().y, 0);
    EXPECT_EQ(line.GetOutlineColor(), 0xFFFFFFFF);
}

// ============================================================================
// Fixture для Rectangle
// ============================================================================

class RectangleFixture : public ::testing::Test
{
protected:
    RectangleFixture()
        : rect(Point(0, 0), Point(10, -20), 0x0000001E, 0x00000005)
    {
        expectedPoints = {
            Point(0, 0),
            Point(10, 0),
            Point(10, -20),
            Point(0, -20)
        };
    }

    CRectangle rect;
    std::vector<Point> expectedPoints;
};

TEST_F(RectangleFixture, Draw)
{
    MockCanvas canvas;

    // Ожидаем один вызов FillPolygon с правильными точками и цветом заливки
    EXPECT_CALL(canvas, FillPolygon(PointsVectorEq(expectedPoints), rect.GetFillColor()))
        .Times(1);

    // Ожидаем 4 вызова DrawLine (порядок не важен)
    EXPECT_CALL(canvas, DrawLine(_, _, rect.GetOutlineColor()))
        .Times(4);

    rect.Draw(canvas);
}

TEST_F(RectangleFixture, DrawWithExactLines)
{
    MockCanvas canvas;

    // Ожидаем заливку
    EXPECT_CALL(canvas, FillPolygon(_, rect.GetFillColor()))
        .Times(1);

    // Ожидаем конкретные линии (порядок может быть любым)
    EXPECT_CALL(canvas, DrawLine(Point(0, 0), Point(10, 0), rect.GetOutlineColor()))
        .Times(1);
    EXPECT_CALL(canvas, DrawLine(Point(10, 0), Point(10, -20), rect.GetOutlineColor()))
        .Times(1);
    EXPECT_CALL(canvas, DrawLine(Point(10, -20), Point(0, -20), rect.GetOutlineColor()))
        .Times(1);
    EXPECT_CALL(canvas, DrawLine(Point(0, -20), Point(0, 0), rect.GetOutlineColor()))
        .Times(1);

    rect.Draw(canvas);
}

TEST_F(RectangleFixture, GetProperties)
{
    EXPECT_EQ(rect.GetLeftTop().x, 0);
    EXPECT_EQ(rect.GetLeftTop().y, 0);
    EXPECT_EQ(rect.GetRightBottom().x, 10);
    EXPECT_EQ(rect.GetRightBottom().y, -20);
    EXPECT_EQ(rect.GetWidth(), 10);
    EXPECT_EQ(rect.GetHeight(), 20);
    EXPECT_EQ(rect.GetOutlineColor(), 0x0000001E);
    EXPECT_EQ(rect.GetFillColor(), 0x00000005);
}

// ============================================================================
// Fixture для Circle
// ============================================================================

class CircleFixture : public ::testing::Test
{
protected:
    CircleFixture()
        : circle(Point(0, 0), 20, 0x00000005, 0x0000000A)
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

TEST_F(CircleFixture, GetProperties)
{
    EXPECT_EQ(circle.GetCenter().x, 0);
    EXPECT_EQ(circle.GetCenter().y, 0);
    EXPECT_DOUBLE_EQ(circle.GetRadius(), 20);
    EXPECT_EQ(circle.GetOutlineColor(), 0x00000005);
    EXPECT_EQ(circle.GetFillColor(), 0x0000000A);
}

// ============================================================================
// Fixture для Triangle
// ============================================================================

class TriangleFixture : public ::testing::Test
{
protected:
    TriangleFixture()
        : triangle(Point(0, 0), Point(0, 10), Point(10, 0), 0x00000014, 0x00000005)
    {
    }

    CTriangle triangle;
};

TEST_F(TriangleFixture, Draw)
{
    MockCanvas canvas;

    std::vector<Point> expectedPoints = {
        triangle.GetVertex1(),
        triangle.GetVertex2(),
        triangle.GetVertex3()
    };

    EXPECT_CALL(canvas, FillPolygon(PointsVectorEq(expectedPoints), triangle.GetFillColor()))
        .Times(1);

    EXPECT_CALL(canvas, DrawLine(_, _, triangle.GetOutlineColor()))
        .Times(3);

    triangle.Draw(canvas);
}

TEST_F(TriangleFixture, DrawWithExactLines)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, FillPolygon(_, triangle.GetFillColor()))
        .Times(1);

    // Ожидаем три конкретные линии
    EXPECT_CALL(canvas, DrawLine(triangle.GetVertex1(), triangle.GetVertex2(), triangle.GetOutlineColor()))
        .Times(1);
    EXPECT_CALL(canvas, DrawLine(triangle.GetVertex2(), triangle.GetVertex3(), triangle.GetOutlineColor()))
        .Times(1);
    EXPECT_CALL(canvas, DrawLine(triangle.GetVertex3(), triangle.GetVertex1(), triangle.GetOutlineColor()))
        .Times(1);

    triangle.Draw(canvas);
}

TEST_F(TriangleFixture, GetProperties)
{
    EXPECT_EQ(triangle.GetVertex1().x, 0);
    EXPECT_EQ(triangle.GetVertex1().y, 0);
    EXPECT_EQ(triangle.GetVertex2().x, 0);
    EXPECT_EQ(triangle.GetVertex2().y, 10);
    EXPECT_EQ(triangle.GetVertex3().x, 10);
    EXPECT_EQ(triangle.GetVertex3().y, 0);
    EXPECT_EQ(triangle.GetOutlineColor(), 0x00000014);
    EXPECT_EQ(triangle.GetFillColor(), 0x00000005);
}

// ============================================================================
// Тесты полиморфизма
// ============================================================================

TEST(PolymorphismTest, DrawRectangleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(4);

    std::unique_ptr<IShape> shape = std::make_unique<CRectangle>(
        Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawCircleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawCircle(_, _, _)).Times(1);
    EXPECT_CALL(canvas, FillCircle(_, _, _)).Times(1);

    std::unique_ptr<IShape> shape = std::make_unique<CCircle>(
        Point(0, 0), 2.0, 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawTriangleViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(3);

    std::unique_ptr<IShape> shape = std::make_unique<CTriangle>(
        Point(0, 0), Point(3, 0), Point(0, 4), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);
}

TEST(PolymorphismTest, DrawLineViaBasePointer)
{
    MockCanvas canvas;

    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(1);

    std::unique_ptr<IShape> shape = std::make_unique<LineSegment>(
        Point(0, 0), Point(5, 0), 0xFF0000);

    shape->Draw(canvas);
}

// ============================================================================
// Тест для множества фигур
// ============================================================================

TEST(DrawAllShapesTest, DrawMultipleShapes)
{
    MockCanvas canvas;

    // Ожидаем вызовы всех типов (хотя бы по одному)
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(AtLeast(1));
    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(AtLeast(1));
    EXPECT_CALL(canvas, DrawCircle(_, _, _)).Times(1);
    EXPECT_CALL(canvas, FillCircle(_, _, _)).Times(1);

    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<CRectangle>(Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<CCircle>(Point(0, 0), 2.0, 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<LineSegment>(Point(0, 0), Point(5, 0), 0xFF0000));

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
    CRectangle rect(Point(100, 200), Point(300, 100), 0xFF0000, 0x00FF00);

    // Ожидаем заливку с правильным цветом
    EXPECT_CALL(canvas, FillPolygon(_, rect.GetFillColor()))
        .Times(1);

    // Ожидаем 4 линии с правильным цветом контура
    EXPECT_CALL(canvas, DrawLine(_, _, rect.GetOutlineColor()))
        .Times(4);

    rect.Draw(canvas);
}

TEST(DrawVerificationTest, CircleDrawsCorrectParameters)
{
    MockCanvas canvas;
    CCircle circle(Point(100, 100), 50.0, 0xFF0000, 0x00FF00);

    EXPECT_CALL(canvas, DrawCircle(circle.GetCenter(), circle.GetRadius(), circle.GetOutlineColor()))
        .Times(1);

    EXPECT_CALL(canvas, FillCircle(circle.GetCenter(), circle.GetRadius(), circle.GetFillColor()))
        .Times(1);

    circle.Draw(canvas);
}

TEST(DrawVerificationTest, TriangleDrawsCorrectLines)
{
    MockCanvas canvas;
    CTriangle tri(Point(100, 100), Point(200, 100), Point(150, 200), 0xFF0000, 0x00FF00);

    EXPECT_CALL(canvas, FillPolygon(_, tri.GetFillColor()))
        .Times(1);

    EXPECT_CALL(canvas, DrawLine(_, _, tri.GetOutlineColor()))
        .Times(3);

    tri.Draw(canvas);
}

// ============================================================================
// Тест с использованием Sequence (проверка порядка вызовов)
// ============================================================================

TEST(OrderVerificationTest, RectangleDrawsFillBeforeLines)
{
    MockCanvas canvas;
    CRectangle rect(Point(0, 0), Point(10, 10), 0xFF0000, 0x00FF00);

    InSequence seq;

    // Сначала должна быть заливка
    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);

    // Потом линии (можно ожидать все 4, но для примера достаточно одной)
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(4);

    rect.Draw(canvas);
}

TEST(OrderVerificationTest, TriangleDrawsFillBeforeLines)
{
    MockCanvas canvas;
    CTriangle tri(Point(0, 0), Point(10, 0), Point(5, 10), 0xFF0000, 0x00FF00);

    InSequence seq;

    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);
    EXPECT_CALL(canvas, DrawLine(_, _, _)).Times(3);

    tri.Draw(canvas);
}

// ============================================================================
// Тест с использованием NiceMock (игнорирование неожиданных вызовов)
// ============================================================================

TEST(NiceMockTest, IgnoreUnexpectedCalls)
{
    NiceMock<MockCanvas> canvas;
    CRectangle rect(Point(0, 0), Point(10, 10), 0xFF0000, 0x00FF00);

    // Ожидаем только заливку, линии нас не волнуют
    EXPECT_CALL(canvas, FillPolygon(_, _)).Times(1);

    rect.Draw(canvas);

    // Тест пройдёт, даже если будут дополнительные вызовы DrawLine
    SUCCEED();
}

// ============================================================================
// Main функция
// ============================================================================

int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}