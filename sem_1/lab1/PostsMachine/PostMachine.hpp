#pragma once

#include <vector>      
#include <memory>     
#include "Tape.hpp"      

/// Индекс, обозначающий остановку программы.
const int STOP_INSTRUCTION_INDEX = -1;

class Command;

/**
 * @brief Основной класс Машины Поста.
 * 
 * Управляет лентой, хранит список команд и выполняет их пошагово.
 */
class PostMachine {
private:
    std::vector<std::unique_ptr<Command>> instructions; ///< Список загруженных команд
    int currentInstructionIndex; ///< Индекс текущей выполняемой команды
    Tape tape; ///< Лента машины
public:

    /**
     * @brief Инициализирует машину в начальном состоянии.
     */
    PostMachine();

    /**
     * @brief Выполнить один шаг программы.
     * @return true, если шаг выполнен успешно.
     * @return false, если программа завершена или произошла ошибка.
     */
    bool step();
       
    /**
     * @brief Получить доступ к ленте (только для чтения).
     */
    const Tape& getTape() const; 

    /**
     * @brief Получить индекс текущей выполняемой команды.
     * @return Целочисленный индекс (начиная с 0).
     */
    int getCurrentInstructionIndex() const;

    /**
     * @brief Установить индекс следующей команды (прыжок).
     * @param index Номер команды в векторе instructions.
     */
    void setCurrentInstructionIndex(int index);

    /**
     * @brief Добавить новую команду в программу.
     * @param command Умный указатель на команду.
     */
    void addInstruction(std::unique_ptr<Command> command); 

    /**
     * @brief Получить общее количество загруженных команд.
     * @return Количество команд (размер программы).
     */
    std::size_t getInstructionsCount() const;
   
    /**
     * @brief Сдвинуть головку ленты.
     * @param side Смещение (обычно 1 для движения вправо или -1 для движения влево).
     */
    void moveHead(int side);

    /**
     * @brief Прочитать символ с ленты под головкой.
     * @return Текущий символ (ONE или ZERO).
     */
    TapeSymbol read() const;

     /**
     * @brief Записать символ на ленту под головку.
     * @param s Символ для записи.
     */
    void write(TapeSymbol s);
};