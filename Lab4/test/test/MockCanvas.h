#pragma once

#include <vector>
#include "../../shapes/Canvas/ICanvas.h"
#include "../../shapes/Objects/Point.h"

// Простой мок для тестирования, не требующий GMock
class MockCanvas : public ICanvas
{
public:
    // Структуры для хранения вызовов
    struct DrawLineCall
    {
        Point from;
        Point to;
        uint32_t lineColor;
    };

    struct FillPolygonCall
    {
        std::vector<Point> points;
        uint32_t fillColor;
    };

    struct DrawCircleCall
    {
        Point center;
        double radius;
        uint32_t lineColor;
    };

    struct FillCircleCall
    {
        Point center;
        double radius;
        uint32_t fillColor;
    };

    // Очистка всех записей
    void Clear()
    {
        drawLineCalls.clear();
        fillPolygonCalls.clear();
        drawCircleCalls.clear();
        fillCircleCalls.clear();
    }

    // Реализация методов ICanvas
    void DrawLine(const Point& from, const Point& to, uint32_t lineColor) override
    {
        drawLineCalls.push_back({ from, to, lineColor });
    }

    void FillPolygon(const std::vector<Point>& points, uint32_t fillColor) override
    {
        fillPolygonCalls.push_back({ points, fillColor });
    }

    void DrawCircle(const Point& center, double radius, uint32_t lineColor) override
    {
        drawCircleCalls.push_back({ center, radius, lineColor });
    }

    void FillCircle(const Point& center, double radius, uint32_t fillColor) override
    {
        fillCircleCalls.push_back({ center, radius, fillColor });
    }

    // Методы для проверки вызовов
    int GetDrawLineCount() const { return drawLineCalls.size(); }
    int GetFillPolygonCount() const { return fillPolygonCalls.size(); }
    int GetDrawCircleCount() const { return drawCircleCalls.size(); }
    int GetFillCircleCount() const { return fillCircleCalls.size(); }

    const DrawLineCall& GetDrawLineCall(int index) const { return drawLineCalls[index]; }
    const FillPolygonCall& GetFillPolygonCall(int index) const { return fillPolygonCalls[index]; }
    const DrawCircleCall& GetDrawCircleCall(int index) const { return drawCircleCalls[index]; }
    const FillCircleCall& GetFillCircleCall(int index) const { return fillCircleCalls[index]; }

    // Проверка наличия конкретной линии
    bool HasDrawLine(const Point& from, const Point& to, uint32_t color) const
    {
        for (const auto& call : drawLineCalls)
        {
            if (call.from.x == from.x && call.from.y == from.y &&
                call.to.x == to.x && call.to.y == to.y &&
                call.lineColor == color)
            {
                return true;
            }
        }
        return false;
    }

    // Проверка наличия заливки полигона
    bool HasFillPolygon(const std::vector<Point>& points, uint32_t color) const
    {
        for (const auto& call : fillPolygonCalls)
        {
            if (call.fillColor != color) continue;
            if (call.points.size() != points.size()) continue;

            bool match = true;
            for (size_t i = 0; i < points.size(); ++i)
            {
                if (call.points[i].x != points[i].x || call.points[i].y != points[i].y)
                {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }

    // Проверка наличия окружности
    bool HasDrawCircle(const Point& center, double radius, uint32_t color) const
    {
        for (const auto& call : drawCircleCalls)
        {
            if (call.center.x == center.x && call.center.y == center.y &&
                std::abs(call.radius - radius) < 1e-9 &&
                call.lineColor == color)
            {
                return true;
            }
        }
        return false;
    }

    bool HasFillCircle(const Point& center, double radius, uint32_t color) const
    {
        for (const auto& call : fillCircleCalls)
        {
            if (call.center.x == center.x && call.center.y == center.y &&
                std::abs(call.radius - radius) < 1e-9 &&
                call.fillColor == color)
            {
                return true;
            }
        }
        return false;
    }

private:
    std::vector<DrawLineCall> drawLineCalls;
    std::vector<FillPolygonCall> fillPolygonCalls;
    std::vector<DrawCircleCall> drawCircleCalls;
    std::vector<FillCircleCall> fillCircleCalls;
};