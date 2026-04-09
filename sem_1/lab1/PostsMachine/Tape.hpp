#pragma once

#include <vector>

/**
 * @brief Перечисление символов ленты.
 */
enum class TapeSymbol {
	ONE = 1,  ///< Символ '1'
	ZERO = 0  ///< Символ '0' (или пустота)
};

/**
 * @brief Класс, представляющий бесконечную ленту Машины Поста.
 * 
 * Лента может динамически расширяться в обе стороны.
 */
class Tape {
private:
	std::vector<TapeSymbol> tape; ///< Хранилище данных ленты
	int position; 				  ///< Текущая позиция головки
public:

	/**
	 * @brief Конструктор по умолчанию.
	 * Создает ленту фиксированного начального размера, заполненную нулями.
	 */
	Tape();

	/**
	 * @brief Получить символ под головкой.
	 * @return Текущий символ (ONE или ZERO).
	 */
	TapeSymbol getCurrent() const;

	/**
	 * @brief Записать символ в текущую ячейку.
	 * @param symbol Символ для записи.
	 */
	void setCurrent(TapeSymbol symbol);

	/**
	 * @brief Получить все данные ленты (для отображения).
	 * @return Вектор символов.
	 */
	const std::vector<TapeSymbol>& getData() const;

	/**
	 * @brief Получить индекс позиции головки.
	 * @return Индекс относительно текущего начала вектора.
	 */
	int getPosition() const;

	/**
	 * @brief Сдвинуть головку.
	 * 
	 * Если головка выходит за границы, лента автоматически расширяется.
	 * @param value Смещение (1 - вправо, -1 - влево).
	 */
	void moveHead(int value);
};