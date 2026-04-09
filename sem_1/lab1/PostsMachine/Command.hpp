#pragma once

#include "Tape.hpp"

class PostMachine;

/**
 * @brief Абстрактный базовый класс для всех команд Машины Поста.
 * 
 * Реализует паттерн проектирования "Command".
 */
class Command {
public:
	virtual ~Command() = default;

	/**
	 * @brief Выполнить команду над машиной.
	 * @param machine Ссылка на управляемую машину.
	 */
	virtual void execute(PostMachine& machine) = 0;
};

/**
 * @brief Команда сдвига головки влево.
 */
class MoveLeft : public Command {
public:
	void execute(PostMachine& machine) override;
};

/**
 * @brief Команда сдвига головки вправо.
 */
class MoveRight : public Command {
public:
	void execute(PostMachine& machine) override;
};

/**
 * @brief Команда записи метки (1).
 */
class Write : public Command {
public:
	void execute(PostMachine& machine) override;
};

/**
 * @brief Команда стирания метки (0).
 */
class Erase : public Command {
public:
	void execute(PostMachine& machine) override;
};

/**
 * @brief Команда условного перехода.
 * 
 * Проверяет текущую ячейку и переходит к разным инструкциям в зависимости от значения (0 или 1).
 */
class ConditionalJump : public Command {
private:
	int firstCondition;  ///< Индекс перехода, если на ленте 1
	int secondCondition; ///< Индекс перехода, если на ленте 0
public:

	/**
	 * @brief Конструктор условного перехода.
	 * @param first Куда прыгать, если видим 1.
	 * @param second Куда прыгать, если видим 0.
	 */
	ConditionalJump(int first, int second);
	void execute(PostMachine& machine) override;
};

/**
 * @brief Команда остановки машины.
 */
class Stop : public Command {
public:
	void execute(PostMachine& machine) override;
};