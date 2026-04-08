#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>

// Подключаем тестируемые классы
#include "../shapesNoCanvas/Objects/CPoint.h"
#include "../shapesNoCanvas/Objects/CLineSegment.h"
#include "../shapesNoCanvas/Objects/CRectangle.h"
#include "../shapesNoCanvas/Objects/CCircle.h"
#include "../shapesNoCanvas/Objects/CTriangle.h"
#include "../shapesNoCanvas/Objects/IShape.h"

// ============================================================================
// Вспомогательные функции
// ============================================================================

bool ContainsSubstring(const std::string& str, const std::string& substr)
{
    return str.find(substr) != std::string::npos;
}

// ============================================================================
// Тесты CPoint
// ============================================================================

TEST(CPointTest, DefaultConstructor)
{
    CPoint p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(CPointTest, ParameterConstructor)
{
    CPoint p(3.5, -2.1);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, -2.1);
}

// ============================================================================
// Тесты CLineSegment
// ============================================================================

TEST(CLineSegmentTest, AreaIsZero)
{
    CLineSegment line(CPoint(0, 0), CPoint(5, 0), 0xFF0000);
    EXPECT_DOUBLE_EQ(line.GetArea(), 0.0);
}

TEST(CLineSegmentTest, Perimeter)
{
    CLineSegment line(CPoint(0, 0), CPoint(3, 4), 0x00FF00);
    EXPECT_NEAR(line.GetPerimeter(), 5.0, 1e-9);
}

TEST(CLineSegmentTest, GetOutlineColor)
{
    CLineSegment line(CPoint(0, 0), CPoint(1, 1), 0x123456);
    EXPECT_EQ(line.GetOutlineColor(), 0x123456u);
}

TEST(CLineSegmentTest, GetPoints)
{
    CPoint start(1, 2);
    CPoint end(3, 4);
    CLineSegment line(start, end, 0xFF0000);

    EXPECT_DOUBLE_EQ(line.GetStartPoint().x, 1.0);
    EXPECT_DOUBLE_EQ(line.GetStartPoint().y, 2.0);
    EXPECT_DOUBLE_EQ(line.GetEndPoint().x, 3.0);
    EXPECT_DOUBLE_EQ(line.GetEndPoint().y, 4.0);
}

TEST(CLineSegmentTest, ToString)
{
    CLineSegment line(CPoint(1, 2), CPoint(3, 4), 0xAABBCC);
    std::string str = line.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "LineSegment"));
    EXPECT_TRUE(ContainsSubstring(str, "start=(1, 2)"));
    EXPECT_TRUE(ContainsSubstring(str, "end=(3, 4)"));
    EXPECT_TRUE(ContainsSubstring(str, "length=2.83"));
    EXPECT_TRUE(ContainsSubstring(str, "outlineColor=#aabbcc"));
}

// ============================================================================
// Тесты CRectangle
// ============================================================================

TEST(CRectangleTest, Dimensions)
{
    CRectangle rect(CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0);
}

TEST(CRectangleTest, AreaAndPerimeter)
{
    CRectangle rect(CPoint(0, 8), CPoint(4, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 32.0);
    EXPECT_DOUBLE_EQ(rect.GetPerimeter(), 24.0);
}

TEST(CRectangleTest, GetCorners)
{
    CPoint leftTop(1, 5);
    CPoint rightBottom(4, 2);
    CRectangle rect(leftTop, rightBottom, 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(rect.GetLeftTop().x, 1.0);
    EXPECT_DOUBLE_EQ(rect.GetLeftTop().y, 5.0);
    EXPECT_DOUBLE_EQ(rect.GetRightBottom().x, 4.0);
    EXPECT_DOUBLE_EQ(rect.GetRightBottom().y, 2.0);
}

TEST(CRectangleTest, GetColors)
{
    CRectangle rect(CPoint(0, 0), CPoint(1, 1), 0x111111, 0x222222);
    EXPECT_EQ(rect.GetOutlineColor(), 0x111111u);
    EXPECT_EQ(rect.GetFillColor(), 0x222222u);
}

TEST(CRectangleTest, ToString)
{
    CRectangle rect(CPoint(1, 10), CPoint(4, 5), 0x112233, 0x445566);
    std::string str = rect.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Rectangle"));
    EXPECT_TRUE(ContainsSubstring(str, "leftTop=(1, 10)"));
    EXPECT_TRUE(ContainsSubstring(str, "rightBottom=(4, 5)"));
    EXPECT_TRUE(ContainsSubstring(str, "width=3.00"));
    EXPECT_TRUE(ContainsSubstring(str, "height=5.00"));
    EXPECT_TRUE(ContainsSubstring(str, "area=15.00"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=16.00"));
}

// ============================================================================
// Тесты CCircle
// ============================================================================

TEST(CCircleTest, GetCenterAndRadius)
{
    CCircle circle(CPoint(10, -5), 7.5, 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(circle.GetRadius(), 7.5);
    EXPECT_DOUBLE_EQ(circle.GetCenter().x, 10.0);
    EXPECT_DOUBLE_EQ(circle.GetCenter().y, -5.0);
}

TEST(CCircleTest, AreaAndPerimeter)
{
    CCircle circle(CPoint(0, 0), 2.0, 0xFF0000, 0x00FF00);
    const double pi = 3.14159265358979323846;

    EXPECT_NEAR(circle.GetArea(), pi * 4.0, 1e-9);
    EXPECT_NEAR(circle.GetPerimeter(), 2 * pi * 2.0, 1e-9);
}

TEST(CCircleTest, GetColors)
{
    CCircle circle(CPoint(0, 0), 1.0, 0xAAABBB, 0xCCCDDD);
    EXPECT_EQ(circle.GetOutlineColor(), 0xAAABBBu);
    EXPECT_EQ(circle.GetFillColor(), 0xCCCDDDu);
}

TEST(CCircleTest, ToString)
{
    CCircle circle(CPoint(2, 3), 5.0, 0xAABBCC, 0xDDEEFF);
    std::string str = circle.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Circle"));
    EXPECT_TRUE(ContainsSubstring(str, "center=(2, 3)"));
    EXPECT_TRUE(ContainsSubstring(str, "radius=5.00"));
    EXPECT_TRUE(ContainsSubstring(str, "area=78.54"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=31.42"));
    EXPECT_TRUE(ContainsSubstring(str, "outlineColor=#aabbcc"));
    EXPECT_TRUE(ContainsSubstring(str, "fillColor=#ddeeff"));
}

// ============================================================================
// Тесты CTriangle
// ============================================================================

TEST(CTriangleTest, AreaRightTriangle)
{
    CTriangle tri(CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 6.0, 1e-9);
}

TEST(CTriangleTest, PerimeterRightTriangle)
{
    CTriangle tri(CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetPerimeter(), 12.0, 1e-9); // 3 + 4 + 5 = 12
}

TEST(CTriangleTest, AreaEquilateral)
{
    // Равносторонний треугольник со стороной 2
    CTriangle tri(CPoint(0, 0), CPoint(2, 0), CPoint(1, 1.7320508075688772), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 1.7320508075688772, 1e-6);
}

TEST(CTriangleTest, GetVertices)
{
    CPoint v1(1, 2), v2(3, 4), v3(5, 6);
    CTriangle tri(v1, v2, v3, 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(tri.GetVertex1().x, 1.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex1().y, 2.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex2().x, 3.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex2().y, 4.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex3().x, 5.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex3().y, 6.0);
}

TEST(CTriangleTest, GetColors)
{
    CTriangle tri(CPoint(0, 0), CPoint(1, 0), CPoint(0, 1), 0x111111, 0x222222);
    EXPECT_EQ(tri.GetOutlineColor(), 0x111111u);
    EXPECT_EQ(tri.GetFillColor(), 0x222222u);
}

TEST(CTriangleTest, ZeroAreaTriangle)
{
    CTriangle tri(CPoint(0, 0), CPoint(1, 1), CPoint(2, 2), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 0.0, 1e-9);
}

TEST(CTriangleTest, ToString)
{
    CTriangle tri(CPoint(0, 0), CPoint(1, 0), CPoint(0, 1), 0x123456, 0x654321);
    std::string str = tri.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Triangle"));
    EXPECT_TRUE(ContainsSubstring(str, "v1=(0, 0)"));
    EXPECT_TRUE(ContainsSubstring(str, "v2=(1, 0)"));
    EXPECT_TRUE(ContainsSubstring(str, "v3=(0, 1)"));
    EXPECT_TRUE(ContainsSubstring(str, "area=0.50"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=3.41"));
}

// ============================================================================
// Тесты полиморфизма (работа через указатель IShape)
// ============================================================================

TEST(PolymorphismTest, RectangleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<CRectangle>(
        CPoint(0, 10), CPoint(5, 0), 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(shape->GetArea(), 50.0);
    EXPECT_DOUBLE_EQ(shape->GetPerimeter(), 30.0);
    EXPECT_EQ(shape->GetOutlineColor(), 0xFF0000u);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Rectangle"));
}

TEST(PolymorphismTest, CircleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<CCircle>(
        CPoint(0, 0), 2.0, 0xFF0000, 0x00FF00);

    const double pi = 3.14159265358979323846;
    EXPECT_NEAR(shape->GetArea(), pi * 4.0, 1e-9);
    EXPECT_NEAR(shape->GetPerimeter(), 2 * pi * 2.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Circle"));
}

TEST(PolymorphismTest, TriangleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<CTriangle>(
        CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0xFF0000, 0x00FF00);

    EXPECT_NEAR(shape->GetArea(), 6.0, 1e-9);
    EXPECT_NEAR(shape->GetPerimeter(), 12.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Triangle"));
}

TEST(PolymorphismTest, LineViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<CLineSegment>(
        CPoint(0, 0), CPoint(5, 0), 0xFF0000);

    EXPECT_DOUBLE_EQ(shape->GetArea(), 0.0);
    EXPECT_NEAR(shape->GetPerimeter(), 5.0, 1e-9);
    EXPECT_EQ(shape->GetOutlineColor(), 0xFF0000u);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "LineSegment"));
}

// ============================================================================
// Тесты для поиска фигуры с максимальной площадью
// ============================================================================

TEST(MaxAreaTest, FindMaxAreaAmongShapes)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    // Линия (площадь 0)
    shapes.push_back(std::make_unique<CLineSegment>(CPoint(0, 0), CPoint(100, 0), 0));

    // Круг радиусом 1 (площадь ~3.14)
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 1.0, 0, 0));

    // Прямоугольник 10x10 (площадь 100)
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 10), CPoint(10, 0), 0, 0));

    // Треугольник (площадь 6)
    shapes.push_back(std::make_unique<CTriangle>(CPoint(0, 0), CPoint(3, 0), CPoint(0, 4), 0, 0));

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) {
            return a->GetArea() < b->GetArea();
        });

    ASSERT_NE(maxIt, shapes.end());
    EXPECT_NEAR((*maxIt)->GetArea(), 100.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring((*maxIt)->ToString(), "Rectangle"));
}

TEST(MaxAreaTest, CircleHasLargestArea)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 5), CPoint(2, 0), 0, 0)); // площадь 10
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 2.0, 0, 0)); // площадь ~12.57
    shapes.push_back(std::make_unique<CTriangle>(CPoint(0, 0), CPoint(4, 0), CPoint(0, 3), 0, 0)); // площадь 6

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    EXPECT_TRUE(ContainsSubstring((*maxIt)->ToString(), "Circle"));
}

TEST(MaxAreaTest, SingleShape)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 5.0, 0, 0));

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    ASSERT_NE(maxIt, shapes.end());
    EXPECT_NEAR((*maxIt)->GetArea(), 78.53981633974483, 1e-9);
}

// ============================================================================
// Тесты для поиска фигуры с минимальным периметром
// ============================================================================

TEST(MinPerimeterTest, FindMinPerimeterAmongShapes)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    // Большая линия (периметр 100)
    shapes.push_back(std::make_unique<CLineSegment>(CPoint(0, 0), CPoint(100, 0), 0));

    // Маленький круг (периметр ~6.28)
    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 1.0, 0, 0));

    // Прямоугольник (периметр 24)
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 8), CPoint(4, 0), 0, 0));

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) {
            return a->GetPerimeter() < b->GetPerimeter();
        });

    ASSERT_NE(minIt, shapes.end());
    EXPECT_TRUE(ContainsSubstring((*minIt)->ToString(), "Circle"));
    EXPECT_LT((*minIt)->GetPerimeter(), 7.0);
}

TEST(MinPerimeterTest, LineHasSmallestPerimeter)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    shapes.push_back(std::make_unique<CCircle>(CPoint(0, 0), 10.0, 0, 0)); // периметр ~62.8
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 10), CPoint(5, 0), 0, 0)); // периметр 30
    shapes.push_back(std::make_unique<CLineSegment>(CPoint(0, 0), CPoint(1, 0), 0)); // периметр 1

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetPerimeter() < b->GetPerimeter(); });

    EXPECT_TRUE(ContainsSubstring((*minIt)->ToString(), "LineSegment"));
    EXPECT_NEAR((*minIt)->GetPerimeter(), 1.0, 1e-9);
}

TEST(MinPerimeterTest, SingleShape)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<CRectangle>(CPoint(0, 10), CPoint(5, 0), 0, 0));

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetPerimeter() < b->GetPerimeter(); });

    ASSERT_NE(minIt, shapes.end());
    EXPECT_DOUBLE_EQ((*minIt)->GetPerimeter(), 30.0);
}

// ============================================================================
// Тесты граничных случаев
// ============================================================================

TEST(EdgeCasesTest, NegativeCoordinatesRectangle)
{
    CRectangle rect(CPoint(-10, 5), CPoint(-5, -5), 0, 0);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 50.0);
}

TEST(EdgeCasesTest, NegativeCoordinatesTriangle)
{
    CTriangle tri(CPoint(-5, -5), CPoint(5, -5), CPoint(0, 5), 0, 0);
    EXPECT_GT(tri.GetArea(), 0.0);
    EXPECT_DOUBLE_EQ(tri.GetArea(), 50.0); // основание 10, высота 10
}

TEST(EdgeCasesTest, VerySmallCircle)
{
    CCircle circle(CPoint(0, 0), 0.001, 0, 0);
    EXPECT_GT(circle.GetArea(), 0.0);
    EXPECT_LT(circle.GetArea(), 0.00001);
}

TEST(EdgeCasesTest, EmptyShapesVector)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    EXPECT_EQ(maxIt, shapes.end());
}

// ============================================================================
// Интеграционные тесты (формат ввода)
// ============================================================================

TEST(IntegrationTest, ParseRectangleCommand)
{
    // Эмуляция команды: rectangle 10 20 30 40 FF0000 00FF00
    std::string command = "rectangle 10 20 30 40 FF0000 00FF00";
    std::istringstream iss(command);

    std::string type;
    iss >> type;

    EXPECT_EQ(type, "rectangle");

    double x, y, width, height;
    std::string outlineColorStr, fillColorStr;

    iss >> x >> y >> width >> height >> outlineColorStr >> fillColorStr;

    EXPECT_DOUBLE_EQ(x, 10.0);
    EXPECT_DOUBLE_EQ(y, 20.0);
    EXPECT_DOUBLE_EQ(width, 30.0);
    EXPECT_DOUBLE_EQ(height, 40.0);
    EXPECT_EQ(outlineColorStr, "FF0000");
    EXPECT_EQ(fillColorStr, "00FF00");
}

TEST(IntegrationTest, ParseCircleCommand)
{
    // Эмуляция команды: circle 100 100 50 FF0000 00FF00
    std::string command = "circle 100 100 50 FF0000 00FF00";
    std::istringstream iss(command);

    std::string type;
    iss >> type;

    EXPECT_EQ(type, "circle");

    double x, y, radius;
    std::string outlineColorStr, fillColorStr;

    iss >> x >> y >> radius >> outlineColorStr >> fillColorStr;

    EXPECT_DOUBLE_EQ(x, 100.0);
    EXPECT_DOUBLE_EQ(y, 100.0);
    EXPECT_DOUBLE_EQ(radius, 50.0);
}

TEST(IntegrationTest, ParseTriangleCommand)
{
    // Эмуляция команды: triangle 0 0 100 0 50 100 FF0000 00FF00
    std::string command = "triangle 0 0 100 0 50 100 FF0000 00FF00";
    std::istringstream iss(command);

    std::string type;
    iss >> type;

    EXPECT_EQ(type, "triangle");

    double x1, y1, x2, y2, x3, y3;
    std::string outlineColorStr, fillColorStr;

    iss >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> outlineColorStr >> fillColorStr;

    EXPECT_DOUBLE_EQ(x1, 0.0);
    EXPECT_DOUBLE_EQ(y1, 0.0);
    EXPECT_DOUBLE_EQ(x2, 100.0);
    EXPECT_DOUBLE_EQ(y2, 0.0);
    EXPECT_DOUBLE_EQ(x3, 50.0);
    EXPECT_DOUBLE_EQ(y3, 100.0);
}

TEST(IntegrationTest, ParseLineCommand)
{
    // Эмуляция команды: line 0 0 100 100 FF0000
    std::string command = "line 0 0 100 100 FF0000";
    std::istringstream iss(command);

    std::string type;
    iss >> type;

    EXPECT_EQ(type, "line");

    double x1, y1, x2, y2;
    std::string outlineColorStr;

    iss >> x1 >> y1 >> x2 >> y2 >> outlineColorStr;

    EXPECT_DOUBLE_EQ(x1, 0.0);
    EXPECT_DOUBLE_EQ(y1, 0.0);
    EXPECT_DOUBLE_EQ(x2, 100.0);
    EXPECT_DOUBLE_EQ(y2, 100.0);
    EXPECT_EQ(outlineColorStr, "FF0000");
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}