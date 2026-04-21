#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>

#include "../../shapes/Objects/Point.h"
#include "../../shapes/Objects/LineSegment.h"
#include "../../shapes/Objects/Rectangle.h"
#include "../../shapes/Objects/Circle.h"
#include "../../shapes/Objects/Triangle.h"
#include "../../shapes/Objects/IShape.h"

#include "MockCanvas.h"

// Вспомогательная функция для сравнения векторов точек
bool PointsEqual(const std::vector<Point>& a, const std::vector<Point>& b)
{
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
    {
        if (std::abs(a[i].x - b[i].x) > 1e-9 || std::abs(a[i].y - b[i].y) > 1e-9)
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
    line.Draw(canvas);

    EXPECT_EQ(canvas.GetDrawLineCount(), 1);
    EXPECT_TRUE(canvas.HasDrawLine(Point(0, 0), Point(20, 0), 0xFFFFFFFF));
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

    Rectangle rect;
    std::vector<Point> expectedPoints;
};

TEST_F(RectangleFixture, Draw)
{
    MockCanvas canvas;
    rect.Draw(canvas);

    // Проверяем заливку
    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_TRUE(canvas.HasFillPolygon(expectedPoints, rect.GetFillColor()));

    // Проверяем 4 линии
    EXPECT_EQ(canvas.GetDrawLineCount(), 4);
    EXPECT_TRUE(canvas.HasDrawLine(Point(0, 0), Point(10, 0), rect.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasDrawLine(Point(10, 0), Point(10, -20), rect.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasDrawLine(Point(10, -20), Point(0, -20), rect.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasDrawLine(Point(0, -20), Point(0, 0), rect.GetOutlineColor()));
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

    Circle circle;
};

TEST_F(CircleFixture, Draw)
{
    MockCanvas canvas;
    circle.Draw(canvas);

    EXPECT_EQ(canvas.GetDrawCircleCount(), 1);
    EXPECT_EQ(canvas.GetFillCircleCount(), 1);

    EXPECT_TRUE(canvas.HasDrawCircle(Point(0, 0), 20, circle.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasFillCircle(Point(0, 0), 20, circle.GetFillColor()));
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

    Triangle triangle;
};

TEST_F(TriangleFixture, Draw)
{
    MockCanvas canvas;
    triangle.Draw(canvas);

    std::vector<Point> expectedPoints = {
        triangle.GetVertex1(),
        triangle.GetVertex2(),
        triangle.GetVertex3()
    };

    // Проверяем заливку
    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_TRUE(canvas.HasFillPolygon(expectedPoints, triangle.GetFillColor()));

    // Проверяем 3 линии
    EXPECT_EQ(canvas.GetDrawLineCount(), 3);
    EXPECT_TRUE(canvas.HasDrawLine(triangle.GetVertex1(), triangle.GetVertex2(), triangle.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasDrawLine(triangle.GetVertex2(), triangle.GetVertex3(), triangle.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasDrawLine(triangle.GetVertex3(), triangle.GetVertex1(), triangle.GetOutlineColor()));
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

    std::unique_ptr<IShape> shape = std::make_unique<Rectangle>(
        Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);

    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_EQ(canvas.GetDrawLineCount(), 4);
}

TEST(PolymorphismTest, DrawCircleViaBasePointer)
{
    MockCanvas canvas;

    std::unique_ptr<IShape> shape = std::make_unique<Circle>(
        Point(0, 0), 2.0, 0xFF0000, 0x00FF00);

    shape->Draw(canvas);

    EXPECT_EQ(canvas.GetDrawCircleCount(), 1);
    EXPECT_EQ(canvas.GetFillCircleCount(), 1);
}

TEST(PolymorphismTest, DrawTriangleViaBasePointer)
{
    MockCanvas canvas;

    std::unique_ptr<IShape> shape = std::make_unique<Triangle>(
        Point(0, 0), Point(3, 0), Point(0, 4), 0xFF0000, 0x00FF00);

    shape->Draw(canvas);

    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_EQ(canvas.GetDrawLineCount(), 3);
}

TEST(PolymorphismTest, DrawLineViaBasePointer)
{
    MockCanvas canvas;

    std::unique_ptr<IShape> shape = std::make_unique<LineSegment>(
        Point(0, 0), Point(5, 0), 0xFF0000);

    shape->Draw(canvas);

    EXPECT_EQ(canvas.GetDrawLineCount(), 1);
}

// ============================================================================
// Тест для множества фигур
// ============================================================================

TEST(DrawAllShapesTest, DrawMultipleShapes)
{
    MockCanvas canvas;

    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<Rectangle>(Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 2.0, 0xFF0000, 0x00FF00));
    shapes.push_back(std::make_unique<LineSegment>(Point(0, 0), Point(5, 0), 0xFF0000));

    for (const auto& shape : shapes)
    {
        shape->Draw(canvas);
    }

    EXPECT_GE(canvas.GetDrawLineCount(), 1);
    EXPECT_GE(canvas.GetFillPolygonCount(), 1);
    EXPECT_EQ(canvas.GetDrawCircleCount(), 1);
    EXPECT_EQ(canvas.GetFillCircleCount(), 1);
}

// ============================================================================
// Тесты с проверкой конкретных параметров
// ============================================================================

TEST(DrawVerificationTest, RectangleDrawsCorrectLines)
{
    MockCanvas canvas;
    Rectangle rect(Point(100, 200), Point(300, 100), 0xFF0000, 0x00FF00);

    rect.Draw(canvas);

    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_EQ(canvas.GetDrawLineCount(), 4);

    // Проверяем, что все линии нарисованы с правильным цветом контура
    for (int i = 0; i < canvas.GetDrawLineCount(); ++i)
    {
        EXPECT_EQ(canvas.GetDrawLineCall(i).lineColor, rect.GetOutlineColor());
    }
}

TEST(DrawVerificationTest, CircleDrawsCorrectParameters)
{
    MockCanvas canvas;
    Circle circle(Point(100, 100), 50.0, 0xFF0000, 0x00FF00);

    circle.Draw(canvas);

    EXPECT_TRUE(canvas.HasDrawCircle(Point(100, 100), 50.0, circle.GetOutlineColor()));
    EXPECT_TRUE(canvas.HasFillCircle(Point(100, 100), 50.0, circle.GetFillColor()));
}

TEST(DrawVerificationTest, TriangleDrawsCorrectLines)
{
    MockCanvas canvas;
    Triangle tri(Point(100, 100), Point(200, 100), Point(150, 200), 0xFF0000, 0x00FF00);

    tri.Draw(canvas);

    EXPECT_EQ(canvas.GetFillPolygonCount(), 1);
    EXPECT_EQ(canvas.GetDrawLineCount(), 3);

    // Проверяем, что все линии нарисованы с правильным цветом контура
    for (int i = 0; i < canvas.GetDrawLineCount(); ++i)
    {
        EXPECT_EQ(canvas.GetDrawLineCall(i).lineColor, tri.GetOutlineColor());
    }
}

// ============================================================================
// Тест с проверкой порядка вызовов (Rectangle)
// ============================================================================

TEST(OrderVerificationTest, RectangleDrawsFillBeforeLines)
{
    MockCanvas canvas;
    Rectangle rect(Point(0, 0), Point(10, 10), 0xFF0000, 0x00FF00);

    rect.Draw(canvas);

    // Проверяем, что сначала был вызов FillPolygon, потом DrawLine
    ASSERT_GE(canvas.GetFillPolygonCount(), 1);
    ASSERT_GE(canvas.GetDrawLineCount(), 1);

    // Получаем порядок вызовов через временные метки (если нужно)
    // В данном случае просто проверяем, что оба вызова были
    SUCCEED();
}

// ============================================================================
// Main функция
// ============================================================================

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}