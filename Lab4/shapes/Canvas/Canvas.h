#pragma once
#include "ICanvas.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class Canvas : public ICanvas
{
public:
	Canvas(int width, int height, const std::string& title);
	~Canvas();

	void DrawLine(const Point& from, const Point& to, uint32_t lineColor) override;
	void FillPolygon(const std::vector<Point>& points, uint32_t fillColor) override;
	void DrawCircle(const Point& center, double radius, uint32_t lineColor) override;
	void FillCircle(const Point& center, double radius, uint32_t fillColor) override;
	void Display();
	void WaitForClose();

private:
	sf::Color ToSfmlColor(uint32_t color) const;
	std::unique_ptr<sf::RenderWindow> m_window;
	std::vector<std::unique_ptr<sf::Drawable>> m_shapes;
	static constexpr float DEFAULT_THICKNESS = 2.0f;
};