#pragma once
#include "../Mail/MailItem.hpp"
#include "../Common/Primitives.hpp"

/**
 * @brief Посылка общего назначения.
 */
class Parcel : public MailItem {
protected:
    Dimensions size;       ///< Габариты посылки.
    double declaredValue;  ///< Объявленная ценность.

public:
    /** @brief Конструктор посылки. */
    Parcel(std::string track, Address sender, Address receiver, double currentWeight, Date date, Priority prior, bool pay, Dimensions dim, double value);

    /**
     * @brief Расчет стоимости посылки.
     * @return Зависит от веса, объема и 10% от объявленной ценности.
     */
    double calculateCost() const override;

    /** @return Объект габаритов. */
    Dimensions getDimensions() const;

    /** @return Объявленная ценность. */
    double getDeclaredValue() const;

    /** @param dim Новые габариты. */
    void setDimensions(const Dimensions& dim);

    /** @param val Новая объявленная ценность. */
    void setDeclaredValue(double val);
};

/**
 * @brief Хрупкая посылка.
 */
class FragileParcel : public Parcel {
private:
    double maxGForce; ///< Максимально допустимая перегрузка (G-Force).

public:
    /** @brief Конструктор хрупкой посылки. */
    FragileParcel(std::string track, Address sender, Address receiver, double currentWeight, Date date, Priority prior, bool pay, Dimensions size, double value, double maxG);

    /**
     * @brief Расчет стоимости.
     * @return Стоимость обычной посылки, увеличенная на 50%.
     */
    double calculateCost() const override;

    /** @return Максимально допустимая перегрузка. */
    double getMaxGForce() const;

    /** @param g Новое ограничение по перегрузке. */
    void setMaxGForce(double g);
};