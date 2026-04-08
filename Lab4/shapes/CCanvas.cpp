#include "CCanvas.h"
#include <cmath>

// Конструктор: инициализирует окно SFML
// Параметры:
//   width, height - размеры окна в пикселях
//   title - заголовок окна
CCanvas::CCanvas(int width, int height, const std::string& title)
	: m_window(std::make_unique<sf::RenderWindow>(
		  sf::VideoMode({ (unsigned int)width, (unsigned int)height }),
		  title))
{
	// m_window инициализируется в списке инициализации
	// Используется std::make_unique для создания умного указателя
}

// Деструктор: закрывает окно, если оно еще открыто
CCanvas::~CCanvas()
{
	if (m_window && m_window->isOpen())
	{
		m_window->close();
	}
}

// Преобразование цвета из формата 0xRRGGBB в sf::Color
// Формат: 32-битное число, где байты расположены так:
//   биты 24-31: альфа-канал (прозрачность) - не используется
//   биты 16-23: красный компонент (R)
//   биты 8-15:  зеленый компонент (G)
//   биты 0-7:   синий компонент (B)
sf::Color CCanvas::ToSfmlColor(uint32_t color) const
{
	// Извлекаем красный компонент (сдвиг на 16 бит вправо)
	uint8_t r = (color >> 16) & 0xFF;
	// Извлекаем зеленый компонент (сдвиг на 8 бит вправо)
	uint8_t g = (color >> 8) & 0xFF;
	// Извлекаем синий компонент (младшие 8 бит)
	uint8_t b = color & 0xFF;
	// Возвращаем цвет (альфа = 255 - полностью непрозрачный)
	return sf::Color(r, g, b);
}

// Рисование линии с использованием прямоугольника с поворотом
// Альтернативный подход к рисованию линии через sf::Vertex
// Преимущество: можно контролировать толщину линии
void CCanvas::DrawLine(const CPoint& from, const CPoint& to, uint32_t lineColor)
{
	// Вычисляем разницу координат между точками
	double dx = to.x - from.x;
	double dy = to.y - from.y;

	// Вычисляем длину линии по теореме Пифагора
	double length = std::sqrt(dx * dx + dy * dy);

	// Создаем тонкий прямоугольник нужной длины и толщины
	auto line = std::make_unique<sf::RectangleShape>(
		sf::Vector2f((float)length, DEFAULT_THICKNESS));

	// Устанавливаем позицию левого верхнего угла прямоугольника
	line->setPosition({ (float)from.x, (float)from.y });

	// Вычисляем угол поворота (в радианах, затем конвертируем в градусы)
	// atan2(dy, dx) возвращает угол между осью X и вектором (dx, dy)
	line->setRotation(sf::radians(std::atan2(dy, dx)));

	// Устанавливаем цвет линии
	line->setFillColor(ToSfmlColor(lineColor));

	// Сохраняем линию для последующей отрисовки
	m_shapes.push_back(std::move(line));
}

// Заливка многоугольника
// points: вектор точек в порядке обхода (по часовой или против часовой стрелки)
void CCanvas::FillPolygon(const std::vector<CPoint>& points, uint32_t fillColor)
{
	// Для многоугольника нужно минимум 3 точки (треугольник)
	if (points.size() < 3)
		return;

	// Создаем выпуклый многоугольник
	auto polygon = std::make_unique<sf::ConvexShape>(points.size());

	// Заполняем вершины многоугольника
	for (size_t i = 0; i < points.size(); ++i)
	{
		// Конвертируем CPoint в sf::Vector2f (тип точек SFML)
		polygon->setPoint(i, sf::Vector2f((float)points[i].x, (float)points[i].y));
	}

	// Устанавливаем цвет заливки
	polygon->setFillColor(ToSfmlColor(fillColor));

	// Сохраняем многоугольник для отрисовки
	m_shapes.push_back(std::move(polygon));
}

// Рисование контура окружности (без заливки)
void CCanvas::DrawCircle(const CPoint& center, double radius, uint32_t lineColor)
{
	// Создаем окружность с заданным радиусом
	auto circle = std::make_unique<sf::CircleShape>((float)radius);

	// SFML рисует окружность от левого верхнего угла ограничивающего прямоугольника
	// Поэтому сдвигаем позицию так, чтобы центр оказался в нужной точке
	// Формула: позиция = (центр.x - радиус, центр.y - радиус)
	circle->setPosition({ (float)(center.x - radius),
		(float)(center.y - radius) });

	// Делаем заливку прозрачной (рисуем только контур)
	circle->setFillColor(sf::Color::Transparent);

	// Устанавливаем толщину контура
	circle->setOutlineThickness(DEFAULT_THICKNESS);

	// Устанавливаем цвет контура
	circle->setOutlineColor(ToSfmlColor(lineColor));

	// Сохраняем окружность для отрисовки
	m_shapes.push_back(std::move(circle));
}

// Рисование залитого круга
void CCanvas::FillCircle(const CPoint& center, double radius, uint32_t fillColor)
{
	// Создаем окружность с заданным радиусом
	auto circle = std::make_unique<sf::CircleShape>((float)radius);

	// Сдвигаем позицию для правильного расположения центра
	circle->setPosition({ (float)(center.x - radius),
		(float)(center.y - radius) });

	// Устанавливаем цвет заливки
	circle->setFillColor(ToSfmlColor(fillColor));

	// Сохраняем круг для отрисовки
	m_shapes.push_back(std::move(circle));
}

// Отображение всех накопленных фигур на экране
void CCanvas::Display()
{
	// Очищаем окно белым цветом (фон)
	m_window->clear(sf::Color::White);

	// Рисуем все сохраненные фигуры в порядке добавления
	for (const auto& shape : m_shapes)
	{
		m_window->draw(*shape);
	}

	// Отображаем нарисованное на экране
	m_window->display();
}

// Ожидание закрытия окна пользователем
// Этот метод вызывается после отображения всех фигур
void CCanvas::WaitForClose()
{
	// Продолжаем, пока окно открыто
	while (m_window->isOpen())
	{
		// Обрабатываем все события окна (нажатия клавиш, движение мыши и т.д.)
		while (const std::optional event = m_window->pollEvent())
		{
			// Если пользователь нажал кнопку закрытия окна (крестик)
			if (event->is<sf::Event::Closed>())
			{
				m_window->close(); // Закрываем окно
			}
		}
	}
}