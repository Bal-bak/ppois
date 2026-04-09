#pragma once
#include "RubiksCube.hpp"
#include <string>
#include <istream>

/**
 * @brief Преобразует Enum цвета в символ.
 * @param c Цвет (например, Color::White).
 * @return Символ (например, 'W').
 */
char colorToChar(Color c);

/**
 * @brief Класс для вывода развертки кубика в консоль.
 */
class ConsoleCubePrinter{
public: 

    /**
     * @brief Печатает полную развертку кубика.
     * 
     * Формат вывода — "крест":
     *       [Up]
     * [Left][Front][Right][Back]
     *       [Down]
     * 
     * @param cube Кубик для печати.
     */
    void print(const RubiksCube& cube) const;
private:

/**
     * @brief Вспомогательный метод для печати одной строки грани.
     * 
     * Выводит символы цветов одной строки грани без переноса строки в конце.
     * Используется для печати боковых граней (L, F, R, B) в одну линию.
     * 
     * @param face Грань, которую печатаем.
     * @param rowIndex Индекс строки внутри этой грани.
     */
    void printRow(const Face& face, std::size_t rowIndex) const;
};

/**
 * @brief Класс для загрузки состояния кубика из текстового файла.
 */
class CubeTextFileLoader{
public:

/**
     * @brief Читает файл и создает объект кубика.
     * 
     * Ожидаемый формат файла:
     * 1. Размер кубика (число).
     * 2. Цвета граней в виде блоков букв.
     * 
     * @param filename Путь к файлу.
     * @return Заполненный объект RubiksCube.
     */
    RubiksCube loadFromFile(const std::string& filename);
private:

    /**
     * @brief Преобразует символ в Enum цвета.
     * @param c Символ (W, Y, B, G, R, O).
     * @return Соответствующий цвет.
     */
    static Color charToColor(char c);

    /**
     * @brief Читает одну грань из файла.
     * 
     * Считывает N строк по N символов, игнорируя пробелы.
     * 
     * @param file Поток ввода (файл).
     * @param cube Кубик, который заполняем.
     * @param face Тип грани, которую сейчас читаем.
     */
    void readFace(std::ifstream& file, RubiksCube& cube, FaceType face);

     /**
     * @brief Считывает размерность кубика из начала файла.
     * @param file Поток ввода.
     * @return Размер кубика (N).
     */
    std::size_t readCubeSize(std::ifstream& file);
};