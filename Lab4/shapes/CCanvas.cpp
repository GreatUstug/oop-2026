//#include "CCanvas.h"
//
//CCanvas::CCanvas(int width, int height, const std::string& title)
//{
//	m_window = std::make_unique<sf::RenderWindow>(
//		sf::VideoMode(width, height), title);
//}
//
//CCanvas::~CCanvas()
//{
//	if (m_window)
//	{
//		m_window->close();
//	}
//}
//
//sf::Color CCanvas::ToSfmlColor(uint32_t color) const
//{
//	uint8_t r = (color >> 16) & 0xFF;
//	uint8_t g = (color >> 8) & 0xFF;
//	uint8_t b = color & 0xFF;
//	return sf::Color(r, g, b);
//}
//
//void CCanvas::DrawLine(const CPoint& from, const CPoint& to, uint32_t lineColor)
//{
//	sf::Vertex line[] = {
//		sf::Vertex(sf::Vector2f(from.x, from.y), ToSfmlColor(lineColor)),
//		sf::Vertex(sf::Vector2f(to.x, to.y), ToSfmlColor(lineColor))
//	};
//	m_window->draw(line, 2, sf::Lines);
//}
//
//void CCanvas::FillPolygon(const std::vector<CPoint>& points, uint32_t fillColor)
//{
//	if (points.size() < 3)
//		return;
//
//	sf::ConvexShape polygon(points.size());
//	polygon.setFillColor(ToSfmlColor(fillColor));
//
//	for (size_t i = 0; i < points.size(); ++i)
//	{
//		polygon.setPoint(i, sf::Vector2f(points[i].x, points[i].y));
//	}
//
//	m_window->draw(polygon);
//}
//
//void CCanvas::DrawCircle(const CPoint& center, double radius, uint32_t lineColor)
//{
//	sf::CircleShape circle(radius);
//	circle.setFillColor(sf::Color::Transparent);
//	circle.setOutlineThickness(1);
//	circle.setOutlineColor(ToSfmlColor(lineColor));
//	circle.setPosition(center.x - radius, center.y - radius);
//	m_window->draw(circle);
//}
//
//void CCanvas::FillCircle(const CPoint& center, double radius, uint32_t fillColor)
//{
//	sf::CircleShape circle(radius);
//	circle.setFillColor(ToSfmlColor(fillColor));
//	circle.setPosition(center.x - radius, center.y - radius);
//	m_window->draw(circle);
//}
//
//void CCanvas::Display()
//{
//	m_window->display();
//}
//
//void CCanvas::WaitForClose()
//{
//	while (m_window->isOpen())
//	{
//		sf::Event event;
//		while (m_window->pollEvent(event))
//		{
//			if (event.type == sf::EventType::Closed)
//				m_window->close();
//		}
//	}
//}