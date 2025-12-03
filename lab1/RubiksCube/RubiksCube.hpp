#pragma once
#include "Face.hpp"
#include <array>
#include <vector>

/// Количество граней у куба (всегда 6).
static const std::size_t COUNT_OF_FACES = 6;
/// Количество случайных поворотов при перемешивании.
static const std::size_t COUNT_OF_SHUFFLE_ITERATIONS = 50;

/**
 * @brief Основной класс Кубика Рубика.
 * 
 * Управляет 6 гранями и логикой их взаимодействия. 
 * Реализует алгоритмы поворота граней, при которых смещаются ряды соседних граней.
 */
class RubiksCube {
public:

	/**
	 * @brief Создает собранный кубик заданного размера.
	 * @param size Размерность кубика (например, 3 для классического кубика 3x3x3).
	 */
	RubiksCube(std::size_t size);

	/**
	 * @brief Повернуть грань.
	 * 
	 * Это основное действие. Поворачивает саму грань и циклически сдвигает 
	 * прилегающие ряды/столбцы у 4-х соседних граней.
	 * 
	 * @param type Какую грань вращать (Front, Up и т.д.).
	 * @param clockwise Направление (true - по часовой, false - против).
	 */
	void rotateFace(FaceType type, bool clockwise);

	/**
	 * @brief Получить размерность кубика.
	 */
	std::size_t getSize() const;

	/**
	 * @brief Получить цвет ячейки на указанной грани.
	 */
	Color getColor(FaceType face, std::size_t row, std::size_t col) const;

	/**
	 * @brief Покрасить ячейку вручную (используется при загрузке из файла).
	 */
	void setColor(FaceType face, std::size_t row, std::size_t col, Color color);

	/**
	 * @brief Получить доступ к объекту грани (только чтение).
	 */
	const Face& getFace(FaceType type) const;

	/**
	 * @brief Перемешать кубик.
	 * 
	 * Выполняет серию случайных поворотов граней.
	 */
	void shuffle();

	/**
	 * @brief Проверить, собран ли кубик.
	 * @return true, если каждая грань состоит из ячеек одного цвета.
	 */
	bool isSolved() const;
private:
	std::size_t size;                       ///< Размер кубика
	std::array<Face, COUNT_OF_FACES> faces;	///< Массив из 6 граней

	/// Внутренний метод для получения доступа к грани на запись.
	Face& getFace(FaceType type); 

	/**
	 * @brief Структура, описывающая соседа грани.
	 * 
	 * Хранит информацию о том, какая грань является соседней, 
	 * какую её часть мы затрагиваем (строку или столбец) и нужно ли инвертировать данные.
	 */
	struct AdjacentFace {
		FaceType typeOfFace;
		bool isFirstStr;
		bool isRow;
		bool reverse;
	};

	/**
	 * @brief Таблица смежности граней.
	 * 
	 * Статическая таблица, описывающая для каждой грани её 4-х соседей 
	 * в порядке обхода по часовой стрелке.
	 */
	static const std::array<std::array<RubiksCube::AdjacentFace, 4>, COUNT_OF_FACES> RelationshipTable;

	/**
	 * @brief Извлекает линию (строку или столбец) с соседней грани.
	 * @param info Структура с описанием, что именно извлекать.
	 */
	std::vector<Color> getLine(const AdjacentFace& info) const;

	/**
	 * @brief Записывает линию (строку или столбец) в соседнюю грань.
	 * @param info Структура с описанием, куда записывать.
	 * @param line Вектор цветов.
	 */
	void setLine(const AdjacentFace& info, const std::vector<Color>& line);
};