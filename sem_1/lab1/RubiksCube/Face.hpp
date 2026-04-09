#pragma once

#include <vector>

/**
 * @brief Возможные цвета наклеек кубика Рубика.
 */
enum class Color {
	White,  ///< Белый (обычно Верх)
	Yellow, ///< Желтый (обычно Низ)
	Blue,  	///< Синий (обычно Перед)
	Green,  ///< Зеленый (обычно Зад)
	Red,    ///< Красный (обычно Лево)
	Orange  ///< Оранжевый (обычно Право)
};

/**
 * @brief Типы граней кубика (стороны света).
 */
enum class FaceType {
	Front, ///< Передняя грань
	Back,  ///< Задняя грань
	Up,    ///< Верхняя грань
	Down,  ///< Нижняя грань
	Left,  ///< Левая грань
	Right  ///< Правая грань
};

/**
 * @brief Класс, представляющий одну грань (сторону) кубика Рубика.
 * 
 * Хранит матрицу цветов и умеет вращаться вокруг своего центра.
 */
class Face {
public:

	/**
	 * @brief Конструктор по умолчанию.
	 */
	Face()=default;

	/**
	 * @brief Создает грань заданного размера и заполняет её одним цветом.
	 * @param color Начальный цвет всех ячеек грани.
	 * @param size Размер грани.
	 */
	Face(Color color, std::size_t size);

	/**
	 * @brief Поворачивает грань на 90 градусов по часовой стрелке.
	 * 
	 * Меняет расположение ячеек внутри матрицы грани.
	 */
	void rotateClockwise();

	/**
	 * @brief Поворачивает грань на 90 градусов против часовой стрелки.
	 */
	void rotateCounterClockwise();

	/**
	 * @brief Получить размер грани.
	 * @return Размерность N (для кубика NxN).
	 */
	std::size_t getSize() const;

	/**
	 * @brief Получить строку цветов.
	 * @param rowIndex Индекс строки (0..N-1).
	 * @return Вектор цветов этой строки.
	 */
	std::vector<Color> getRow(std::size_t rowIndex) const;

	/**
	 * @brief Заменить строку цветов.
	 * @param rowIndex Индекс строки.
	 * @param newRow Вектор новых цветов (должен совпадать по размеру).
	 */
	void setRow(std::size_t rowIndex, const std::vector<Color>& newRow);

	/**
	 * @brief Получить столбец цветов.
	 * @param columnIndex Индекс столбца.
	 * @return Вектор цветов этого столбца.
	 */
	std::vector<Color> getColumn(std::size_t columnIndex) const;

	/**
	 * @brief Заменить столбец цветов.
	 * @param columnIndex Индекс столбца.
	 * @param newColumn Вектор новых цветов.
	 */
	void setColumn(std::size_t columnIndex, const std::vector<Color>& newColumn);

	/**
	 * @brief Получить цвет конкретной ячейки.
	 * @param row Индекс строки.
	 * @param col Индекс столбца.
	 * @return Цвет ячейки.
	 */
	Color getColor(std::size_t row, std::size_t col) const;

	/**
	 * @brief Установить цвет конкретной ячейки.
	 * @param row Индекс строки.
	 * @param col Индекс столбца.
	 * @param c Новый цвет.
	 */
	void setColor(std::size_t row, std::size_t col, Color c);
private:
	std::vector<std::vector<Color>> cells; ///< Двумерный массив цветов (N x N)
};