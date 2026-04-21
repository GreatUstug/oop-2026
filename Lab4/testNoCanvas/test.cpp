#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <vector>
#include <algorithm>
#include <sstream>
#include <fstream>
#include "../shapesNoCanvas/Objects/Point.h"
#include "../shapesNoCanvas/Objects/LineSegment.h"
#include "../shapesNoCanvas/Objects/Rectangle.h"
#include "../shapesNoCanvas/Objects/Circle.h"
#include "../shapesNoCanvas/Objects/Triangle.h"
#include "../shapesNoCanvas/Objects/IShape.h"


bool ContainsSubstring(const std::string& str, const std::string& substr)
{
    return str.find(substr) != std::string::npos;
}


TEST(CPointTest, DefaultConstructor)
{
    Point p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(CPointTest, ParameterConstructor)
{
    Point p(3.5, -2.1);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, -2.1);
}


TEST(CLineSegmentTest, AreaIsZero)
{
    LineSegment line(Point(0, 0), Point(5, 0), 0xFF0000);
    EXPECT_DOUBLE_EQ(line.GetArea(), 0.0);
}

TEST(CLineSegmentTest, Perimeter)
{
    LineSegment line(Point(0, 0), Point(3, 4), 0x00FF00);
    EXPECT_NEAR(line.GetPerimeter(), 5.0, 1e-9);
}

TEST(CLineSegmentTest, GetOutlineColor)
{
    LineSegment line(Point(0, 0), Point(1, 1), 0x123456);
    EXPECT_EQ(line.GetOutlineColor(), 0x123456u);
}

TEST(CLineSegmentTest, GetPoints)
{
    Point start(1, 2);
    Point end(3, 4);
    LineSegment line(start, end, 0xFF0000);

    EXPECT_DOUBLE_EQ(line.GetStartPoint().x, 1.0);
    EXPECT_DOUBLE_EQ(line.GetStartPoint().y, 2.0);
    EXPECT_DOUBLE_EQ(line.GetEndPoint().x, 3.0);
    EXPECT_DOUBLE_EQ(line.GetEndPoint().y, 4.0);
}

TEST(CLineSegmentTest, ToString)
{
    LineSegment line(Point(1, 2), Point(3, 4), 0xAABBCC);
    std::string str = line.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "LineSegment"));
    EXPECT_TRUE(ContainsSubstring(str, "start=(1, 2)"));
    EXPECT_TRUE(ContainsSubstring(str, "end=(3, 4)"));
    EXPECT_TRUE(ContainsSubstring(str, "length=2.83"));
    EXPECT_TRUE(ContainsSubstring(str, "outlineColor=#aabbcc"));
}

TEST(CRectangleTest, Dimensions)
{
    Rectangle rect(Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0);
}

TEST(CRectangleTest, AreaAndPerimeter)
{
    Rectangle rect(Point(0, 8), Point(4, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 32.0);
    EXPECT_DOUBLE_EQ(rect.GetPerimeter(), 24.0);
}

TEST(CRectangleTest, GetCorners)
{
    Point leftTop(1, 5);
    Point rightBottom(4, 2);
    Rectangle rect(leftTop, rightBottom, 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(rect.GetLeftTop().x, 1.0);
    EXPECT_DOUBLE_EQ(rect.GetLeftTop().y, 5.0);
    EXPECT_DOUBLE_EQ(rect.GetRightBottom().x, 4.0);
    EXPECT_DOUBLE_EQ(rect.GetRightBottom().y, 2.0);
}

TEST(CRectangleTest, GetColors)
{
    Rectangle rect(Point(0, 0), Point(1, 1), 0x111111, 0x222222);
    EXPECT_EQ(rect.GetOutlineColor(), 0x111111u);
    EXPECT_EQ(rect.GetFillColor(), 0x222222u);
}

TEST(CRectangleTest, ToString)
{
    Rectangle rect(Point(1, 10), Point(4, 5), 0x112233, 0x445566);
    std::string str = rect.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Rectangle"));
    EXPECT_TRUE(ContainsSubstring(str, "leftTop=(1, 10)"));
    EXPECT_TRUE(ContainsSubstring(str, "rightBottom=(4, 5)"));
    EXPECT_TRUE(ContainsSubstring(str, "width=3.00"));
    EXPECT_TRUE(ContainsSubstring(str, "height=5.00"));
    EXPECT_TRUE(ContainsSubstring(str, "area=15.00"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=16.00"));
}

TEST(CCircleTest, GetCenterAndRadius)
{
    Circle circle(Point(10, -5), 7.5, 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(circle.GetRadius(), 7.5);
    EXPECT_DOUBLE_EQ(circle.GetCenter().x, 10.0);
    EXPECT_DOUBLE_EQ(circle.GetCenter().y, -5.0);
}

TEST(CCircleTest, AreaAndPerimeter)
{
    Circle circle(Point(0, 0), 2.0, 0xFF0000, 0x00FF00);
    const double pi = 3.14159265358979323846;

    EXPECT_NEAR(circle.GetArea(), pi * 4.0, 1e-9);
    EXPECT_NEAR(circle.GetPerimeter(), 2 * pi * 2.0, 1e-9);
}

TEST(CCircleTest, GetColors)
{
    Circle circle(Point(0, 0), 1.0, 0xAAABBB, 0xCCCDDD);
    EXPECT_EQ(circle.GetOutlineColor(), 0xAAABBBu);
    EXPECT_EQ(circle.GetFillColor(), 0xCCCDDDu);
}

TEST(CCircleTest, ToString)
{
    Circle circle(Point(2, 3), 5.0, 0xAABBCC, 0xDDEEFF);
    std::string str = circle.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Circle"));
    EXPECT_TRUE(ContainsSubstring(str, "center=(2, 3)"));
    EXPECT_TRUE(ContainsSubstring(str, "radius=5.00"));
    EXPECT_TRUE(ContainsSubstring(str, "area=78.54"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=31.42"));
    EXPECT_TRUE(ContainsSubstring(str, "outlineColor=#aabbcc"));
    EXPECT_TRUE(ContainsSubstring(str, "fillColor=#ddeeff"));
}

TEST(CTriangleTest, AreaRightTriangle)
{
    Triangle tri(Point(0, 0), Point(3, 0), Point(0, 4), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 6.0, 1e-9);
}

TEST(CTriangleTest, PerimeterRightTriangle)
{
    Triangle tri(Point(0, 0), Point(3, 0), Point(0, 4), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetPerimeter(), 12.0, 1e-9); // 3 + 4 + 5 = 12
}

TEST(CTriangleTest, AreaEquilateral)
{
    Triangle tri(Point(0, 0), Point(2, 0), Point(1, 1.7320508075688772), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 1.7320508075688772, 1e-6);
}

TEST(CTriangleTest, GetVertices)
{
    Point v1(1, 2), v2(3, 4), v3(5, 6);
    Triangle tri(v1, v2, v3, 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(tri.GetVertex1().x, 1.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex1().y, 2.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex2().x, 3.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex2().y, 4.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex3().x, 5.0);
    EXPECT_DOUBLE_EQ(tri.GetVertex3().y, 6.0);
}

TEST(CTriangleTest, GetColors)
{
    Triangle tri(Point(0, 0), Point(1, 0), Point(0, 1), 0x111111, 0x222222);
    EXPECT_EQ(tri.GetOutlineColor(), 0x111111u);
    EXPECT_EQ(tri.GetFillColor(), 0x222222u);
}

TEST(CTriangleTest, ZeroAreaTriangle)
{
    Triangle tri(Point(0, 0), Point(1, 1), Point(2, 2), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 0.0, 1e-9);
}

TEST(CTriangleTest, ToString)
{
    Triangle tri(Point(0, 0), Point(1, 0), Point(0, 1), 0x123456, 0x654321);
    std::string str = tri.ToString();

    EXPECT_TRUE(ContainsSubstring(str, "Triangle"));
    EXPECT_TRUE(ContainsSubstring(str, "v1=(0, 0)"));
    EXPECT_TRUE(ContainsSubstring(str, "v2=(1, 0)"));
    EXPECT_TRUE(ContainsSubstring(str, "v3=(0, 1)"));
    EXPECT_TRUE(ContainsSubstring(str, "area=0.50"));
    EXPECT_TRUE(ContainsSubstring(str, "perimeter=3.41"));
}

TEST(PolymorphismTest, RectangleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<Rectangle>(
        Point(0, 10), Point(5, 0), 0xFF0000, 0x00FF00);

    EXPECT_DOUBLE_EQ(shape->GetArea(), 50.0);
    EXPECT_DOUBLE_EQ(shape->GetPerimeter(), 30.0);
    EXPECT_EQ(shape->GetOutlineColor(), 0xFF0000u);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Rectangle"));
}

TEST(PolymorphismTest, CircleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<Circle>(
        Point(0, 0), 2.0, 0xFF0000, 0x00FF00);

    const double pi = 3.14159265358979323846;
    EXPECT_NEAR(shape->GetArea(), pi * 4.0, 1e-9);
    EXPECT_NEAR(shape->GetPerimeter(), 2 * pi * 2.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Circle"));
}

TEST(PolymorphismTest, TriangleViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<Triangle>(
        Point(0, 0), Point(3, 0), Point(0, 4), 0xFF0000, 0x00FF00);

    EXPECT_NEAR(shape->GetArea(), 6.0, 1e-9);
    EXPECT_NEAR(shape->GetPerimeter(), 12.0, 1e-9);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "Triangle"));
}

TEST(PolymorphismTest, LineViaBasePointer)
{
    std::unique_ptr<IShape> shape = std::make_unique<LineSegment>(
        Point(0, 0), Point(5, 0), 0xFF0000);

    EXPECT_DOUBLE_EQ(shape->GetArea(), 0.0);
    EXPECT_NEAR(shape->GetPerimeter(), 5.0, 1e-9);
    EXPECT_EQ(shape->GetOutlineColor(), 0xFF0000u);
    EXPECT_TRUE(ContainsSubstring(shape->ToString(), "LineSegment"));
}

TEST(MaxAreaTest, FindMaxAreaAmongShapes)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    shapes.push_back(std::make_unique<LineSegment>(Point(0, 0), Point(100, 0), 0));

    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 1.0, 0, 0));

    shapes.push_back(std::make_unique<Rectangle>(Point(0, 10), Point(10, 0), 0, 0));

    shapes.push_back(std::make_unique<Triangle>(Point(0, 0), Point(3, 0), Point(0, 4), 0, 0));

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

    shapes.push_back(std::make_unique<Rectangle>(Point(0, 5), Point(2, 0), 0, 0));
    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 2.0, 0, 0));
    shapes.push_back(std::make_unique<Triangle>(Point(0, 0), Point(4, 0), Point(0, 3), 0, 0)); 

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    EXPECT_TRUE(ContainsSubstring((*maxIt)->ToString(), "Circle"));
}

TEST(MaxAreaTest, SingleShape)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 5.0, 0, 0));

    auto maxIt = std::max_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetArea() < b->GetArea(); });

    ASSERT_NE(maxIt, shapes.end());
    EXPECT_NEAR((*maxIt)->GetArea(), 78.53981633974483, 1e-9);
}

TEST(MinPerimeterTest, FindMinPerimeterAmongShapes)
{
    std::vector<std::unique_ptr<IShape>> shapes;

    shapes.push_back(std::make_unique<LineSegment>(Point(0, 0), Point(100, 0), 0));

    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 1.0, 0, 0));

    shapes.push_back(std::make_unique<Rectangle>(Point(0, 8), Point(4, 0), 0, 0));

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

    shapes.push_back(std::make_unique<Circle>(Point(0, 0), 10.0, 0, 0)); // ~62.8
    shapes.push_back(std::make_unique<Rectangle>(Point(0, 10), Point(5, 0), 0, 0)); // 30
    shapes.push_back(std::make_unique<LineSegment>(Point(0, 0), Point(1, 0), 0)); // 1

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetPerimeter() < b->GetPerimeter(); });

    EXPECT_TRUE(ContainsSubstring((*minIt)->ToString(), "LineSegment"));
    EXPECT_NEAR((*minIt)->GetPerimeter(), 1.0, 1e-9);
}

TEST(MinPerimeterTest, SingleShape)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<Rectangle>(Point(0, 10), Point(5, 0), 0, 0));

    auto minIt = std::min_element(shapes.begin(), shapes.end(),
        [](const auto& a, const auto& b) { return a->GetPerimeter() < b->GetPerimeter(); });

    ASSERT_NE(minIt, shapes.end());
    EXPECT_DOUBLE_EQ((*minIt)->GetPerimeter(), 30.0);
}

TEST(EdgeCasesTest, NegativeCoordinatesRectangle)
{
    Rectangle rect(Point(-10, 5), Point(-5, -5), 0, 0);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 5.0);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 10.0);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 50.0);
}

TEST(EdgeCasesTest, NegativeCoordinatesTriangle)
{
    Triangle tri(Point(-5, -5), Point(5, -5), Point(0, 5), 0, 0);
    EXPECT_GT(tri.GetArea(), 0.0);
    EXPECT_DOUBLE_EQ(tri.GetArea(), 50.0); // осн 10, выc 10
}

TEST(EdgeCasesTest, VerySmallCircle)
{
    Circle circle(Point(0, 0), 0.001, 0, 0);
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

TEST(IntegrationTest, ParseRectangleCommand)
{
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

//на неправильный ввод вывод а также пограничные случаи. неполные тесты

// ============================================================================
// Тесты на неправильный ввод (invalid input)
// ============================================================================

TEST(InvalidInputTest, EmptyCommand)
{
    std::string command = "";
    std::istringstream iss(command);
    std::string type;
    iss >> type;
    EXPECT_TRUE(type.empty());
}

TEST(InvalidInputTest, UnknownShapeType)
{
    std::string command = "unknown 1 2 3 4 FF0000 00FF00";
    std::istringstream iss(command);
    std::string type;
    iss >> type;
    EXPECT_EQ(type, "unknown");
}

TEST(InvalidInputTest, InvalidColorFormat)
{
    std::string command = "line 0 0 10 10 GGGGGG";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_EQ(color, "GGGGGG");
}

TEST(InvalidInputTest, ColorTooShort)
{
    std::string command = "line 0 0 10 10 F00";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_EQ(color.size(), 3u);
}

TEST(InvalidInputTest, ColorTooLong)
{
    std::string command = "line 0 0 10 10 FFFFFF00";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_EQ(color.size(), 8u);
}

TEST(InvalidInputTest, NegativeRadius)
{
    Circle circle(Point(0, 0), -5.0, 0xFF0000, 0x00FF00);
    double radius = circle.GetRadius();
    EXPECT_TRUE(radius == -5.0 || radius == 5.0);
}

TEST(InvalidInputTest, ZeroWidthRectangle)
{
    Rectangle rect(Point(0, 10), Point(0, 0), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetWidth(), 0.0);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 0.0);
}

TEST(InvalidInputTest, ZeroHeightRectangle)
{
    Rectangle rect(Point(0, 10), Point(5, 10), 0xFF0000, 0x00FF00);
    EXPECT_DOUBLE_EQ(rect.GetHeight(), 0.0);
    EXPECT_DOUBLE_EQ(rect.GetArea(), 0.0);
}

TEST(InvalidInputTest, NonHexCharactersInColor)
{
    std::string command = "line 0 0 10 10 XYZABC";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    bool hasNonHex = false;
    for (char c : color) {
        if (!std::isxdigit(c)) hasNonHex = true;
    }
    EXPECT_TRUE(hasNonHex);
}

TEST(InvalidInputTest, ExtraSpacesInCommand)
{
    std::string command = "  line   0   0   10   10   FF0000  ";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_EQ(type, "line");
    EXPECT_DOUBLE_EQ(x1, 0.0);
    EXPECT_DOUBLE_EQ(y1, 0.0);
    EXPECT_DOUBLE_EQ(x2, 10.0);
    EXPECT_DOUBLE_EQ(y2, 10.0);
    EXPECT_EQ(color, "FF0000");
}

TEST(InvalidInputTest, TabSeparatedCommand)
{
    std::string command = "line\t0\t0\t10\t10\tFF0000";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_EQ(type, "line");
    EXPECT_DOUBLE_EQ(x1, 0.0);
    EXPECT_DOUBLE_EQ(y1, 0.0);
    EXPECT_DOUBLE_EQ(x2, 10.0);
    EXPECT_DOUBLE_EQ(y2, 10.0);
    EXPECT_EQ(color, "FF0000");
}

TEST(InvalidInputTest, MixedCaseShapeType)
{
    std::string command = "LiNe 0 0 10 10 FF0000";
    std::istringstream iss(command);
    std::string type;
    iss >> type;
    EXPECT_EQ(type, "LiNe");
}

TEST(InvalidInputTest, ScientificNotationCoordinates)
{
    std::string command = "line 1e-5 2e-6 1e5 2e6 FF0000";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_DOUBLE_EQ(x1, 1e-5);
    EXPECT_DOUBLE_EQ(y1, 2e-6);
    EXPECT_DOUBLE_EQ(x2, 1e5);
    EXPECT_DOUBLE_EQ(y2, 2e6);
}

TEST(InvalidInputTest, DecimalCoordinates)
{
    std::string command = "line 1.5 2.7 3.14 4.99 FF0000";
    std::istringstream iss(command);
    std::string type;
    double x1, y1, x2, y2;
    std::string color;
    iss >> type >> x1 >> y1 >> x2 >> y2 >> color;
    EXPECT_DOUBLE_EQ(x1, 1.5);
    EXPECT_DOUBLE_EQ(y1, 2.7);
    EXPECT_DOUBLE_EQ(x2, 3.14);
    EXPECT_DOUBLE_EQ(y2, 4.99);
}

TEST(BoundaryTest, RectangleWithVerySmallPositiveDimensions)
{
    Rectangle rect(Point(0, 1e-200), Point(1e-200, 0), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(rect.GetWidth(), 1e-200, 1e-210);
    EXPECT_NEAR(rect.GetHeight(), 1e-200, 1e-210);
    EXPECT_NEAR(rect.GetArea(), 1e-400, 1e-410);
    EXPECT_NEAR(rect.GetPerimeter(), 4e-200, 1e-210);
}

TEST(BoundaryTest, RectangleWithVeryLargeNegativeDimensions)
{
    Rectangle rect(Point(0, 0), Point(-1e200, -1e200), 0xFF0000, 0x00FF00);
    double width = rect.GetWidth();
    double height = rect.GetHeight();
    EXPECT_TRUE(width <= 0 || width >= 1e199);
}

TEST(BoundaryTest, LineSegmentWithMaxColor)
{
    LineSegment line(Point(0, 0), Point(1, 1), 0xFFFFFF);
    EXPECT_EQ(line.GetOutlineColor(), 0xFFFFFFu);
}

TEST(BoundaryTest, LineSegmentWithMinColor)
{
    LineSegment line(Point(0, 0), Point(1, 1), 0x000000);
    EXPECT_EQ(line.GetOutlineColor(), 0x000000u);
}

TEST(BoundaryTest, CircleWithMaxColorValues)
{
    Circle circle(Point(0, 0), 1.0, 0xFFFFFF, 0xFFFFFF);
    EXPECT_EQ(circle.GetOutlineColor(), 0xFFFFFFu);
    EXPECT_EQ(circle.GetFillColor(), 0xFFFFFFu);
}

TEST(BoundaryTest, CircleWithMinColorValues)
{
    Circle circle(Point(0, 0), 1.0, 0x000000, 0x000000);
    EXPECT_EQ(circle.GetOutlineColor(), 0x000000u);
    EXPECT_EQ(circle.GetFillColor(), 0x000000u);
}

TEST(BoundaryTest, RectangleWithMaxColorValues)
{
    Rectangle rect(Point(0, 1), Point(1, 0), 0xFFFFFF, 0xFFFFFF);
    EXPECT_EQ(rect.GetOutlineColor(), 0xFFFFFFu);
    EXPECT_EQ(rect.GetFillColor(), 0xFFFFFFu);
}

TEST(BoundaryTest, RectangleWithMinColorValues)
{
    Rectangle rect(Point(0, 1), Point(1, 0), 0x000000, 0x000000);
    EXPECT_EQ(rect.GetOutlineColor(), 0x000000u);
    EXPECT_EQ(rect.GetFillColor(), 0x000000u);
}

TEST(BoundaryTest, TriangleWithMaxColorValues)
{
    Triangle tri(Point(0, 0), Point(1, 0), Point(0, 1), 0xFFFFFF, 0xFFFFFF);
    EXPECT_EQ(tri.GetOutlineColor(), 0xFFFFFFu);
    EXPECT_EQ(tri.GetFillColor(), 0xFFFFFFu);
}

TEST(BoundaryTest, TriangleWithMinColorValues)
{
    Triangle tri(Point(0, 0), Point(1, 0), Point(0, 1), 0x000000, 0x000000);
    EXPECT_EQ(tri.GetOutlineColor(), 0x000000u);
    EXPECT_EQ(tri.GetFillColor(), 0x000000u);
}

TEST(BoundaryTest, VeryLargeNumberOfShapes)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    for (int i = 0; i < 10000; ++i)
    {
        shapes.push_back(std::make_unique<Circle>(Point(i, i), 1.0, 0, 0));
    }
    EXPECT_EQ(shapes.size(), 10000);
}

TEST(BoundaryTest, ShapesWithExtremeCoordinatesCombined)
{
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<LineSegment>(Point(-1e100, -1e100), Point(1e100, 1e100), 0));
    shapes.push_back(std::make_unique<Circle>(Point(1e100, 1e100), 1e100, 0, 0));
    shapes.push_back(std::make_unique<Rectangle>(Point(-1e100, 1e100), Point(1e100, -1e100), 0, 0));
    shapes.push_back(std::make_unique<Triangle>(Point(-1e100, -1e100), Point(1e100, -1e100), Point(0, 1e100), 0, 0));

    for (const auto& shape : shapes)
    {
        EXPECT_GE(shape->GetArea(), 0.0);
        EXPECT_GE(shape->GetPerimeter(), 0.0);
    }
}

TEST(BoundaryTest, MixedValidAndInvalidCommands)
{
    std::vector<std::string> commands = {
        "line 0 0 10 10 FF0000",
        "invalid command here",
        "circle 5 5 5 FF00FF 00FF00",
        "rectangle 0 10 10 10 FFFFFF 000000",
        "triangle 0 0 10 0 5 10 123456 654321",
        "",
        "line 1 2 3",
        "circle 100"
    };

    int validCount = 0;
    for (const auto& cmd : commands)
    {
        if (!cmd.empty())
        {
            std::istringstream iss(cmd);
            std::string type;
            iss >> type;
            if (type == "line" || type == "circle" || type == "rectangle" || type == "triangle")
            {
                validCount++;
            }
        }
    }
    EXPECT_EQ(validCount, 4);
}

TEST(BoundaryTest, TriangleAreaZeroWithLargeCoordinates)
{
    Triangle tri(Point(0, 0), Point(1e100, 1e100), Point(2e100, 2e100), 0xFF0000, 0x00FF00);
    EXPECT_NEAR(tri.GetArea(), 0.0, 1e90);
}

TEST(BoundaryTest, CirclePerimeterConsistency)
{
    Circle circle(Point(0, 0), 1.0, 0, 0);
    double perimeter = circle.GetPerimeter();
    double area = circle.GetArea();
    EXPECT_NEAR(perimeter * perimeter / (4 * 3.141592653589793), area, 1e-9);
}

TEST(BoundaryTest, RectanglePerimeterConsistency)
{
    Rectangle rect(Point(0, 5), Point(3, 0), 0, 0);
    double width = rect.GetWidth();
    double height = rect.GetHeight();
    double expectedPerimeter = 2 * (width + height);
    EXPECT_DOUBLE_EQ(rect.GetPerimeter(), expectedPerimeter);
}