#pragma once
#include <string>
#include <iostream>
#include "../Common/Primitives.hpp"
#include "../Mail/MailItem.hpp"
#include "../Exceptions/Exceptions.hpp"

/**
 * @brief Класс чека об оплате услуги.
 */
class Receipt {
private:
    Date date;                  ///< Дата совершения транзакции.
    double amount;              ///< Сумма платежа.
    std::string cashierName;    ///< Имя кассира, оформившего чек.
    std::string transactionId;  ///< Уникальный идентификатор транзакции.
    bool isDigital;             ///< Флаг: является ли чек электронным.

public:
    /** @brief Конструктор чека. */
    Receipt(const Date& d, double sum, const std::string& cashier, bool digital = false);
    
    /** @brief Выводит текстовое представление чека в консоль. */
    void print() const;
    
    /** @brief Симулирует отправку чека на электронную почту. @param email Адрес получателя. */
    void sendToEmail(const std::string& email);
    
    /** @return Идентификатор транзакции. */
    std::string getTransactionId() const;
    
    /** @return Сумма чека. */
    double getAmount() const;
};

/**
 * @brief Класс электронных весов для взвешивания посылок.
 */
class ElectronicScale {
private:
    double maxWeightLimit; ///< Максимальный предел взвешивания (кг).
    double precision;      ///< Погрешность/точность весов.
    double tareWeight;     ///< Установленный вес тары (обнуление).
    bool isCalibrated;     ///< Статус калибровки прибора.
    double batteryLevel;   ///< Уровень заряда батареи весов (0-100).

public:
    /** @brief Конструктор весов с параметрами по умолчанию. */
    ElectronicScale();

    /** @brief Устанавливает вес тары для обнуления. @param weight Вес тары. @throws InvalidDataException если вес отрицателен. */
    void setTare(double weight);
    
    /** @brief Проводит процедуру калибровки весов. */
    void calibrate();

    /**
     * @brief Взвешивает почтовое отправление.
     * @param item Объект для взвешивания.
     * @return Чистый вес предмета за вычетом тары.
     * @throws OverweightItemException Если вес выше лимита весов.
     * @throws InvalidDataException Если весы не откалиброваны или разряжены.
     */
    double weighItem(const MailItem& item); 

    /** @return Текущий заряд батареи. */
    double getBatteryLevel() const;
    
    /** @return true, если прибор готов к работе (откалиброван). */
    bool getIsCalibrated() const;
};

/**
 * @brief Класс кассового аппарата отделения.
 */
class CashRegister {
private:
    double currentShiftBalance; ///< Сумма накопленных средств за текущую смену.
    int transactionCount;       ///< Количество проведенных операций.
    bool shiftOpen;             ///< Статус кассовой смены.
    Date currentDate;           ///< Текущая системная дата кассы.
    int paperRollPercentage;    ///< Остаток бумаги для печати чеков (0-100).
    double maxCashLimit;        ///< Лимит наличности в кассе до инкассации.
    std::string serialNumber;   ///< Серийный номер кассового аппарата.

public:
    /** @brief Конструктор кассового аппарата. */
    CashRegister();

    /** @brief Открывает кассовую смену. */
    void openShift();

    /** @brief Закрывает смену и обнуляет баланс. @return Сумма выручки за смену. @throws ShiftClosedException если смена уже закрыта. */
    double closeShift();

    /**
     * @brief Регистрирует платеж и выдает чек.
     * @param amount Сумма оплаты. @param cashierName Имя сотрудника.
     * @return Объект сформированного чека.
     * @throws InvalidDataException Если закончилась бумага.
     */
    Receipt acceptPayment(double amount, const std::string& cashierName);

    /** @brief Устанавливает новый рулон бумаги (100%). */
    void replacePaperRoll();
    
    /** @brief Выводит в консоль итоговый отчет за смену (Z-отчет). */
    void printZReport() const;

    /** @return true, если касса готова к приему платежей. */
    bool isShiftOpen() const;
    
    /** @return Текущая сумма в кассе. */
    double getBalance() const;
    
    /** @return Процент остатка бумаги. */
    int getPaperRollPercentage() const;
    
    /** @return Серийный номер устройства. */
    std::string getSerialNumber() const;
};

/**
 * @brief Класс упаковочной коробки.
 */
class Box {
private:
    Dimensions dimensions; ///< Внешние размеры коробки.
    double price;          ///< Стоимость коробки как товара.
    std::string material;  ///< Материал изготовления.
    bool isRecyclable;     ///< Возможность вторичной переработки.

public:
    /** @brief Конструктор коробки. */
    Box(Dimensions dim, double p, std::string mat = "Cardboard");

    /** @return Цена коробки. */
    double getPrice() const;
    
    /** @return Объект размеров коробки. */
    Dimensions getSize() const;
    
    /** @return Название материала. */
    std::string getMaterial() const;
    
    /** @return Строка с названием материала и пометкой о переработке. */
    std::string getEcoInfo() const;
};