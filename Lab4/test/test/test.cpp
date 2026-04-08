// ShapesTests.cpp
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>

// Подключаем ваши заголовки
// Убедитесь, что пути правильные относительно файла теста
#include "../../shapes/Objects/CPoint.h"
#include "../../shapes/Objects/CLineSegment.h"
#include "../../shapes/Objects/CRectangle.h"
#include "../../shapes/Objects/CCircle.h"
#include "../../shapes/Objects/CTriangle.h"
#include "../../shapes/Objects/IShape.h"
#include "../../shapes/ICanvas.h"
#include "./MockCanvas.h"

// ============================================================================
// Вспомогательная функция для проверки наличия подстроки (замена HasSubstr)
// ============================================================================
bool ContainsSubstring(const std::string& str, const std::string& substr) {
    return str.find(substr) != std::string::npos;
}

// ============================================================================
// Тесты для CPoint
// ============================================================================
TEST(CPointTest, DefaultConstructor) {
    CPoint p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(CPointTest, ParameterizedConstructor) {
    CPoint p(3.5, -2.1);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, -2.1);
}

// ============================================================================
// Тесты для CLineSegment
// ============================================================================
TEST(CLineSegmentTest, GetAreaIsZero) {
    CLineSegment line(CPoint(0, 0), CPoint(3, 4), 0xFF0000);
    EXPECT_DOUBLE_EQ(line.GetArea(), 0.0);
}

TEST(CLineSegmentTest, GetPerimeterPythagorean) {
    // Треугольник 3-4-5
    CLineSegment line(CPoint(0, 0), CPoint(3, 4), 0x00FF00);
    EXPECT_NEAR(line.GetPerimeter(), 5.0, 1e-9);
}

TEST(CLineSegmentTest, ToStringContainsType) {
    CLineSegment line(CPoint(1, 2), CPoint(3, 4), 0xAABBCC);
    std::string str = line.ToString();

    // Простая проверка через find вместо HasSubstr
    EXPECT_TRUE(ContainsSubstring(str, "LineSegment"));
    EXPECT_TRUE(ContainsSubstring(str, "start=(1, 2)"));
    EXPECT_TRUE(ContainsSubstring(str, "end=(3, 4)"));
}

// ============================================================================
// Тесты для CRectangle
// ============================================================================
TEST(CRectangleTest, GetDimensions) {
    // LeftTop(0, 10), RightBottom(5, 0) -> Width=5, Height=10
    CRectangle rect(CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0);
}

TEST(CRectangleTest, GetAreaAndPerimeter) {
    CRectangle rect(CPoint(0, 8), CPoint(4, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 32.0);   // 4 * 8
    EXPECT_DOUBLE_EQ(rect.GetPerimeter(), 24.0); // 2 * (4 + 8)
}

TEST(CRectangleTest, ToStringFormat) {
    CRectangle rect(CPoint(1, 10), CPoint(4, 5), 0x112233, 0x445566);
    std::string str = rect.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Rectangle"));
    EXPECT_TRUE(ContainsSubstring(str, "leftTop=(1, 10)"));
    EXPECT_TRUE(ContainsSubstring(str, "rightBottom=(4, 5)"));
    EXPECT_TRUE(ContainsSubstring(str, "area=15.0")); // 3 * 5
}

// ============================================================================
// Тесты для CCircle
// ============================================================================
TEST(CCircleTest, GetRadiusAndCenter) {
    CCircle circle(CPoint(10, -5), 7.5, 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(circle.GetRadius(), 7.5);

    CPoint center = circle.GetCenter();
    EXPECT_DOUBLE_EQ(center.x, 10.0);
    EXPECT_DOUBLE_EQ(center.y, -5.0);
}

TEST(CCircleTest, GetAreaAndPerimeter) {
    CCircle circle(CPoint(0, 0), 2.0, 0xFF0000, 0x00FF00);

    // PI берем из cmath как M_PI или вычисляем, если std::numbers не доступен
    const double pi = 3.14159265358979323846;

    double expectedArea = pi * 2.0 * 2.0;
    double expectedPerimeter = 2 * pi * 2.0;

    EXPECT_NEAR(circle.GetArea(), expectedArea, 1e-9);
    EXPECT_NEAR(circle.GetPerimeter(), expectedPerimeter, 1e-9);
}

TEST(CCircleTest, ToStringFormat) {
    CCircle circle(CPoint(2, 3), 5.0, 0xAABBCC, 0xDDEEFF);
    std::string str = circle.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Circle"));
    EXPECT_TRUE(ContainsSubstring(str, "center=(2, 3)"));
    EXPECT_TRUE(ContainsSubstring(str, "radius=5.00"));
    EXPECT_TRUE(ContainsSubstring(str, "outlineColor=#aabbcc"));
}

// ============================================================================
// Тесты для CTriangle
// ============================================================================
TEST(CTriangleTest, GetAreaRightTriangle) {
    // Прямоугольный треугольник с катетами 3 и 4
    // Вершины: (0,0), (3,0), (0,4)
    CTriangle tri(CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 6.0, 1e-9); // 0.5 * 3 * 4
}

TEST(CTriangleTest, GetPerimeterEquilateral) {
    // Равносторонний треугольник со стороной 2
    // Высота = sqrt(3) approx 1.732
    CTriangle tri(CPoint(0, 0), CPoint(2, 0), CPoint(1, 1.7320508), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetPerimeter(), 6.0, 1e-4);
}

TEST(CTriangleTest, ToStringFormat) {
    CTriangle tri(CPoint(0, 0), CPoint(1, 0), CPoint(0, 1), 0x123456, 0x654321);
    std::string str = tri.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Triangle"));
    EXPECT_TRUE(ContainsSubstring(str, "v1=(0, 0)"));
    EXPECT_TRUE(ContainsSubstring(str, "area=0.50"));
}

// ============================================================================
// Тесты на полиморфизм (через указатели IShape)
// ============================================================================
TEST(PolymorphismTest, RectangleViaBasePointer) {
    std::unique_ptr<IShape> shape = std::make_unique<CRectangle>(
        CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00
    );

    EXPECT_DOUBLE_EQ(shape->GetArea(), 50.0);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Rectangle"));
}

TEST(PolymorphismTest, CircleViaBasePointer) {
    std::unique_ptr<IShape> shape = std::make_unique<CCircle>(
        CPoint(0, 0), 1.0, 0xFF0000, 0x00FF00
    );

    const double pi = 3.14159265358979323846;
    EXPECT_NEAR(shape->GetArea(), pi, 1e-9);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Circle"));
}

// ============================================================================
// Тесты алгоритмов (Max Area / Min Perimeter)
// ============================================================================
TEST(AlgorithmsTest, FindMaxArea) {
    std::vector<std::unique_ptr<IShape>> shapes;

    // Круг радиусом 1 -> Area ~3.14
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 1.0, 0, 0));
    // Прямоугольник 10x10 -> Area 100
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 10), CPoint(10, 0), 0, 0));

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    ASSERT_NE(maxIt, shapes.end());
    EXPECT_NEAR((*maxIt)->GetArea(), 100.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring((*maxIt)->ToString(), "Rectangle"));
}

TEST(AlgorithmsTest, FindMinPerimeter) {
    std::vector<std::unique_ptr<IShape>> shapes;

    // Длинная линия -> Perimeter 100
    shapes.push_back(std::make_unique<CLineSegment>(CPoint(0, 0), CPoint(100, 0), 0));
    // Маленький круг -> Perimeter ~6.28
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 1.0, 0, 0));

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetPerimeter() < b->GetPerimeter(); });

    ASSERT_NE(minIt, shapes.end());
    EXPECT_TRUE((*minIt)->GetPerimeter() < 10.0);
    EXPECT_TRUE(ContainsSubstring((*minIt)->ToString(), "Circle"));
}

// ============================================================================
// Тесты граничных случаев
// ============================================================================
TEST(EdgeCasesTest, NegativeCoordinates) {
    CRectangle rect(CPoint(-10, 5), CPoint(-5, -5), 0, 0);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);  // -5 - (-10)
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0); // 5 - (-5)
    EXPECT_DOUBLE_EQ(rect.GetArea(), 50.0);
}

TEST(EdgeCasesTest, ZeroAreaTriangle) {
    // Вырожденный треугольник (точки на одной линии)
    CTriangle tri(CPoint(0, 0), CPoint(1, 1), CPoint(2, 2), 0, 0);
    EXPECT_NEAR(tri.GetArea(), 0.0, 1e-9);
}

TEST(ICanvasTest, InterfaceExists) {
    SUCCEED() << "ICanvas interface should exist";
}

// Main функция для запуска
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}