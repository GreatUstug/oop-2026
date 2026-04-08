#pragma once
#include "ICanvas.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class CCanvas : public ICanvas
{
public:
	// Конструктор: создает окно для рисования
	// width - ширина окна в пикселях
	// height - высота окна в пикселях
	// title - заголовок окна
	CCanvas(int width, int height, const std::string& title);

	// Деструктор: закрывает окно и освобождает ресурсы
	~CCanvas();

	// Рисует линию от точки from до точки to указанным цветом
	void DrawLine(const CPoint& from, const CPoint& to, uint32_t lineColor) override;

	// Заливает многоугольник указанным цветом
	// points - вектор точек вершин многоугольника
	// fillColor - цвет заливки в формате 0xRRGGBB
	void FillPolygon(const std::vector<CPoint>& points, uint32_t fillColor) override;

	// Рисует контур окружности (без заливки)
	// center - центр окружности
	// radius - радиус
	// lineColor - цвет контура
	void DrawCircle(const CPoint& center, double radius, uint32_t lineColor) override;

	// Рисует залитый круг
	// center - центр круга
	// radius - радиус
	// fillColor - цвет заливки
	void FillCircle(const CPoint& center, double radius, uint32_t fillColor) override;

	// Отображает все нарисованные фигуры на экране
	void Display();

	// Ожидает закрытия окна пользователем
	void WaitForClose();

private:
	// Конвертирует цвет из формата 0xRRGGBB в sf::Color
	sf::Color ToSfmlColor(uint32_t color) const;

	// Окно для отображения графики
	std::unique_ptr<sf::RenderWindow> m_window;

	// Хранилище всех графических объектов для отрисовки
	// Используется умный указатель для автоматического управления памятью
	std::vector<std::unique_ptr<sf::Drawable>> m_shapes;

	// Толщина линий при рисовании (в пикселях)
	static constexpr float DEFAULT_THICKNESS = 2.0f;
};