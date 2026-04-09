#pragma once
#include <string>
#include <tuple>
#include "../Exceptions/Exceptions.hpp"

/**
 * @brief Класс для работы с датой и временем.
 */
class Date {
private:
    int day;    ///< День месяца.
    int month;  ///< Месяц.
    int year;   ///< Год.
    int hour;   ///< Час.
    int minute; ///< Минута.

    /**
     * @brief Внутренняя валидация даты.
     * @param d День. @param m Месяц. @param y Год.
     * @return true, если дата корректна.
     */
    bool isValid(int d, int m, int y) const;

public:
    /** @brief Конструктор по умолчанию. */
    Date() = default;
    /** @brief Конструктор даты. */
    Date(int d, int m, int y);
    /** @brief Конструктор даты и времени. */
    Date(int d, int m, int y, int h, int min);
    
    /** @return День месяца. */
    int getDay() const;
    /** @return Месяц. */
    int getMonth() const;
    /** @return Год. */
    int getYear() const;
    /** @return Час. */
    int getHour() const;

    /** @brief Установить дату. @param d День. @param m Месяц. @param y Год. */
    void setDate(int d, int m, int y);
    /** @brief Установить время. @param h Час. @param min Минута. */
    void setTime(int h, int min);

    /** @return true, если текущее время с 9 до 18. */
    bool isWorkingHours() const;
    /** @return Строковое представление ДД.ММ.ГГГГ. */
    std::string toString() const;
    /** @brief Оператор сравнения дат. @return true, если текущая дата раньше. */
    bool operator<(const Date& other) const;
};

/**
 * @brief Физические размеры (Длина, Ширина, Высота).
 */
class Dimensions {
private:
    double length; ///< Длина объекта.
    double width;  ///< Ширина объекта.
    double height; ///< Высота объекта.
public:
    /** @param l Длина. @param w Ширина. @param h Высота. */
    Dimensions(double l, double w, double h);

    /** @return Длина. */
    double getLength() const;
    /** @return Ширина. */
    double getWidth() const;
    /** @return Высота. */
    double getHeight() const;
    /** @return Объем (L * W * H). */
    double getVolume() const;

    /** @brief Изменить размеры. @param l Длина. @param w Ширина. @param h Высота. */
    void setDimensions(double l, double w, double h);

    /** @brief Проверка: поместится ли этот объект внутрь другого. @param other Внешние габариты. @return true, если помещается. */
    bool fitsIn(const Dimensions& other) const;
};

/**
 * @brief Почтовый адрес.
 */
class Address {
private:
    std::string country;     ///< Страна.
    std::string city;        ///< Город.
    std::string street;      ///< Улица.
    std::string houseNumber; ///< Номер дома.
    std::string zipCode;     ///< Почтовый индекс.
public:
    /** @brief Конструктор адреса. */
    Address(std::string country, std::string city, std::string street, std::string house, std::string zip);
    
    /** @return Название страны. */
    std::string getCountry() const;
    /** @return Название города. */
    std::string getCity() const;
    /** @return Название улицы. */
    std::string getStreet() const;                                                                                                                                                                              
    /** @return Номер дома. */
    std::string getHouseNumber() const;
    /** @return Почтовый индекс. */
    std::string getZipCode() const;
    
    /** @param newCountry Страна. */
    void setCountry(const std::string& newCountry);
    /** @param newCity Город. */
    void setCity(const std::string& newCity);
    /** @param newStreet Улица. */
    void setStreet(const std::string& newStreet);
    /** @param newhouse Номер дома. */
    void setHouseNumber(const std::string& newhouse);
    /** @param newZip Индекс. */
    void setZipCode(const std::string& newZip);
    
    /** @return Строка "Страна, Город, Улица Дом". */
    std::string toString() const;
    /** @return true, если Страна, Город и Улица заполнены. */
    bool isValid() const;
    /** @brief Сравнение адресов по индексу, улице и дому. @return true, если адреса идентичны. */
    bool operator==(const Address& other) const;
};