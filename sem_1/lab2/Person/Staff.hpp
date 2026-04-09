#pragma once
#include "Person.hpp"
#include "../Common/Primitives.hpp"

class DeliveryRoute;
class Vehicle; 
class CashRegister;

/**
 * @brief Базовый класс для сотрудников, занимающихся транспортировкой грузов.
 */
class Carrier : public Employee {
protected:
    DeliveryRoute* currentRoute; ///< Указатель на текущий назначенный маршрут.

public:
    /** @brief Конструктор перевозчика. */
    Carrier(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
            int id, double sal, int exp, std::string dep);

    /** @return true, если за сотрудником закреплен активный маршрут. */
    bool isBusy() const override;

    /** @brief Освобождает сотрудника от маршрута. */
    void completeRoute();
    
    /** @brief Назначает сотруднику маршрут для доставки. @param route Указатель на объект маршрута. */
    virtual void assignRoute(DeliveryRoute* route);

    /** @brief Начинает выполнение закрепленного маршрута. */
    virtual void startRoute(); 

    virtual void executeMovement(double distance, Vehicle* vehicle) = 0;

};

/**
 * @brief Класс пешего почтальона.
 */
class Postman : public Carrier {
private:
    int deliveryAreaCode;      ///< Код закрепленного района доставки.
    double bagCapacity;        ///< Грузоподъемность почтовой сумки.
    double deviceBatteryLevel; ///< Уровень заряда рабочего терминала (0-100).
    int dailySteps;            ///< Количество пройденных шагов за текущий день.

public:
    /** @brief Конструктор почтальона. */
    Postman(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
            int id, double salary, int exp, int area);

    /** @return "Postman". */
    std::string getRole() const override;

    /** @brief Назначает маршрут и регистрирует сотрудника в этом маршруте. */
    void assignRoute(DeliveryRoute* route) override;
    
    /** @brief Начинает маршрут с проверкой заряда устройства. @throws InvalidDataException При низком заряде. */
    void startRoute() override;
    
    /** @brief Регистрирует пройденное расстояние и тратит заряд устройства. @param km Дистанция в км. */
    void walkDistance(double km);

    /** @brief Заряжает рабочее устройство до 100%. */
    void chargeDevice();

    /** @brief Выводит в консоль отчет о шагах и заряде. */
    void printActivityReport() const;

    /** @return Код района. */
    int getDeliveryAreaCode() const;

    /** @return Лимит веса сумки. */
    double getBagCapacity() const;

    /** @return Текущий заряд устройства. */
    double getDeviceBatteryLevel() const;

    /** @return Пройденные шаги. */
    int getDailySteps() const;

    /** @param cap Новая вместимость сумки. */
    void setBagCapacity(double cap);

    void executeMovement(double distance, Vehicle* vehicle) override;
};

/**
 * @brief Класс менеджера отделения. Управляет бюджетом и персоналом.
 */
class Manager : public Employee {
private:
    int securityLevel;       ///< Уровень доступа в системе (1-10).
    double departmentBudget; ///< Бюджет отдела, доступный для трат.
    int subordinatesCount;   ///< Количество подчиненных сотрудников.

public:
    /** @brief Конструктор менеджера. */
    Manager(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
            int id, double salary, int level, int exp);

    /** @return "Manager". */
    std::string getRole() const override;

    /** @brief Официально открывает рабочую смену офиса. */
    void openShift();

    /** @brief Одобряет траты из бюджета отдела. @param amount Сумма. @throws InsufficientFundsException Если бюджет мал. */
    void approveExpense(double amount);

    /** @brief Проводит собрание с подчиненными. */
    void holdMeeting();

    /** @return Текущий уровень доступа. */
    int getSecurityLevel() const;

    /** @return Доступный остаток бюджета. */
    double getDepartmentBudget() const;

    /** @return Количество подчиненных. */
    int getSubordinatesCount() const;

    /** @param budget Установить новый лимит бюджета. */
    void setDepartmentBudget(double budget);
};

/**
 * @brief Класс водителя транспортного средства.
 */
class Driver : public Carrier {
private:
    std::string licenseCategory; ///< Категория водительского удостоверения.
    Date licenseExpiryDate;      ///< Дата истечения срока действия прав.
    int penaltyPoints;           ///< Количество штрафных баллов (0-12).
    bool medicalCheckPassed;     ///< Статус прохождения медосмотра.
    Vehicle* myVehicle;          ///< Указатель на закрепленный автомобиль.

public:
    /** @brief Конструктор водителя. */
    Driver(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
           int id, double sal, int exp, std::string category, Vehicle* vehicle);

    /** @return "Driver". */
    std::string getRole() const override;

    /** @brief Назначает маршрут и автомобиль для выполнения. */
    void assignRoute(DeliveryRoute* route) override;

    /** @brief Начинает маршрут. @throws DriverUnavailableException Если не пройден медосмотр или много штрафов. */
    void startRoute() override;

    /** @brief Начисляет штрафные баллы. @param points Количество баллов. */
    void addPenalty(int points);

    /** @brief Помечает медосмотр как успешно пройденный. */
    void passMedicalCheck();

    /** @return Категория прав. */
    std::string getLicenseCategory() const;

    /** @return Срок действия прав. */
    Date getLicenseExpiryDate() const;

    /** @return Количество штрафных баллов. */
    int getPenaltyPoints() const;

    /** @return true, если медосмотр актуален. */
    bool isMedicalCheckPassed() const;

    /** @param vehicle Закрепить за водителем другой автомобиль. */
    void setVehicle(Vehicle* vehicle);

    void executeMovement(double distance, Vehicle* vehicle) override;
};

/**
 * @brief Класс кассира. Работает с клиентами и денежными средствами.
 */
class Cashier : public Employee {
private:
    int cashDeskNumber;   ///< Номер кассового окна/терминала.
    bool shiftOpen;       ///< Статус текущей смены.
    int errorsMade;       ///< Количество ошибок, допущенных при расчетах.
    double cashCollected; ///< Сумма наличных, фактически находящихся у кассира.

public:
    /** @brief Конструктор кассира. */
    Cashier(std::string name, std::string phone, std::string mail, PassportData passport, Address address,
            int id, double salary, int exp, int deskNumber);

    /** @return "Cashier". */
    std::string getRole() const override;

    /** @brief Открывает кассовую смену кассира. */
    void openShift();

    /** @brief Закрывает кассовую смену кассира. */
    void closeShift();

    /** @brief Передает выручку в инкассацию. @return Сумма переданных средств. */
    double handoverCash();

    /** @brief Принимает платеж через кассовый аппарат. @param reg Ссылка на кассу. @param amount Сумма. */
    void acceptPayment(CashRegister& reg, double amount); 

    /** @return Номер кассового окна. */
    int getCashDeskNumber() const;

    /** @return true, если кассир на смене. */
    bool isShiftOpen() const;

    /** @return Количество зафиксированных ошибок. */
    int getErrorsMade() const;

    /** @return Сумма собранных наличных. */
    double getCashCollected() const;
};