#pragma once
#include "MailItem.hpp"

/** @brief Форматы бумажных писем. */
enum class LetterFormat { 
    Standart, ///< Обычный конверт.
    A4,       ///< Большой конверт формата А4.
    Heavy     ///< Тяжелое письмо.
};

/** @brief Методы получения письма. */
enum class DeliveryMethod { 
    SelfPickUp,  ///< Получение в отделении.
    HomeDelivery ///< Доставка почтальоном на дом.
};

/**
 * @brief Класс обычного письма.
 */
class Letter : public MailItem {
protected:
    LetterFormat letterFormat; ///< Формат письма.

public:
    /** @brief Конструктор письма. */
    Letter(std::string track, Address sender, Address receiver, double weight, Date date, Priority prior, bool pay, LetterFormat format);
    
    /**
     * @brief Расчет стоимости письма.
     * @return Вес, умноженный на коэффициент 50.0.
     */
    double calculateCost() const override;

    /** @return Текущий формат письма. */
    LetterFormat getFormat() const;

    /** @param format Новый формат письма. */
    void setFormat(LetterFormat format);
};

/**
 * @brief Заказное письмо с расширенными опциями.
 */
class RegisteredLetter : public Letter {
private:
    DeliveryMethod typeOfDelivery; ///< Способ вручения.

public:
    /** @brief Конструктор заказного письма. */
    RegisteredLetter(std::string track, Address sender, Address receiver, double weight, 
        Date date, Priority prior, bool pay, LetterFormat format, DeliveryMethod type);
    
    /**
     * @brief Расчет стоимости.
     * @return Стоимость обычного письма, умноженная на 2.
     */
    double calculateCost() const override;

    /** @return Выбранный метод доставки. */
    DeliveryMethod getDeliveryMethod() const;

    /** @param type Новый метод доставки. */
    void setDeliveryMethod(DeliveryMethod type);
};

/**
 * @brief Открытка.
 */
class Postcard : public MailItem {
private:
    std::string imageUrl; ///< Ссылка на изображение открытки.

public:
    /** @brief Конструктор открытки. */
    Postcard(std::string track, Address sender, Address receiver, Date date, Priority prior, bool pay, std::string img);
    
    /**
     * @brief Расчет стоимости.
     * @return Фиксированная стоимость 5.0.
     */
    double calculateCost() const override;

    /** @return Ссылка на изображение. */
    std::string getImageUrl() const;
};