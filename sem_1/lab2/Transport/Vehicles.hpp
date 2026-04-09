#pragma once
#include <string>
#include <iostream>
#include "../Exceptions/Exceptions.hpp"
#include "../Common/Primitives.hpp"

/**
 * @brief Базовый класс любого транспортного средства почтовой службы.
 */
class Vehicle {
protected:
    double maxCapacity;        ///< Максимальная грузоподъемность (кг).
    double currentLoad;        ///< Текущий вес загруженного груза (кг).
    double averageSpeed;       ///< Средняя скорость движения (км/ч).
    double totalMileage;       ///< Общий пробег за все время (км).
    double technicalCondition; ///< Состояние ТС от 0 до 100%.
    Date lastServiceDate;      ///< Дата последнего технического обслуживания.
    bool isBusy;               ///< Статус: находится ли транспорт в рейсе.

public:
    /** @brief Конструктор транспорта. @param capacity Грузоподъемность. @param speed Средняя скорость. */
    Vehicle(double capacity, double speed);

    /** @brief Виртуальный деструктор. */
    virtual ~Vehicle() = default;

    /** 
     * @brief Загружает груз в транспортное средство.
     * @param weight Вес груза в кг.
     * @return true если загрузка прошла успешно.
     * @throws VehicleOverloadException Если превышена вместимость.
     */
    bool loadCargo(double weight);

    /** @brief Полностью освобождает транспорт от груза. */
    void unloadAll();
    
    /** @brief Оценивает время в пути. @param distance Дистанция. @return Ожидаемое время в часах. */
    virtual double estimateTravelTime(double distance) const;

    /** @brief Проверяет возможность проехать дистанцию. @param distance Дистанция. @return true если возможно. */
    virtual bool canCoverDistance(double distance) const;

    /** 
     * @brief Регистрирует поездку, увеличивая пробег и износ.
     * @param distance Пройденное расстояние в км.
     */
    virtual void registerTravel(double distance);
    
    /** @return true, если состояние ниже 50% или пробег больше 10000 км. */
    bool isMaintenanceNeeded() const;

    /** @brief Восстанавливает техническое состояние до 100%. */
    void performMaintenance();

    /** @return Грузоподъемность (кг). */
    double getMaxCapacity() const;

    /** @return Текущий вес груза (кг). */
    double getCurrentLoad() const;

    /** @return Средняя скорость (км/ч). */
    double getAverageSpeed() const;

    /** @return Общий пробег (км). */
    double getTotalMileage() const;

    /** @return Техническое состояние (0-100). */
    double getTechnicalCondition() const;

    /** @return Дата последнего ТО. */
    Date getLastServiceDate() const;

    /** @return true, если машина занята. */
    bool getIsBusy() const;

    /** @param status Установить флаг занятости. */
    void setBusy(bool status);

    /** @param speed Установить новую среднюю скорость. */
    void setAverageSpeed(double speed);
};

/**
 * @brief Моторное транспортное средство, требующее топлива.
 */
class MotorVehicle : public Vehicle {
protected:
    std::string licensePlate; ///< Государственный номерной знак.
    std::string fuelType;     ///< Тип используемого топлива.
    double fuelLevel;         ///< Текущее количество топлива в баке.
    double fuelConsumption;   ///< Расход топлива на 100 км.
    double tankCapacity;      ///< Максимальный объем бака.
    
public:
    /** @brief Конструктор моторного ТС. */
    MotorVehicle(double capacity, double speed, std::string plate,
         double consumption, double tankCap, std::string fuel = "Diesel");

    /** @brief Заправляет автомобиль. @param amount Объем топлива. */
    void refuel(double amount);

    /** @brief Проверяет, хватит ли топлива на дистанцию. */
    bool canCoverDistance(double distance) const override;

    /** 
     * @brief Регистрация поездки с расходом топлива.
     * @throws FuelDepletedException Если топливо закончилось во время пути.
     */
    void registerTravel(double distance) override; 

    /** @return Номерной знак. */
    std::string getLicensePlate() const;

    /** @return Тип топлива. */
    std::string getFuelType() const;

    /** @return Уровень топлива. */
    double getFuelLevel() const;

    /** @return Расход на 100 км. */
    double getFuelConsumption() const;

    /** @return Объем бака. */
    double getTankCapacity() const;

    /** @param plate Установить новый номерной знак. */
    void setLicensePlate(const std::string& plate);
};

/**
 * @brief Класс грузового автомобиля.
 */
class Truck : public MotorVehicle {
private:
    bool hasTrailer; ///< Флаг наличия прицепа.

public:
    /** @brief Конструктор грузовика. */
    Truck(std::string plate, double capacity, bool trailer);
    
    /** @return true, если грузовик с прицепом. */
    bool getHasTrailer() const;

    /** @param trailer Установить флаг наличия прицепа. */
    void setHasTrailer(bool trailer);
};

/**
 * @brief Класс фургона для перевозки мелких посылок.
 */
class Van : public MotorVehicle {
private:
    bool sideDoorOpen; ///< Флаг открытой боковой двери.
    bool rearDoorOpen; ///< Флаг открытой задней двери.

public:
    /** @brief Конструктор фургона. */
    Van(std::string plate);

    /** @brief Открывает/закрывает выбранные двери. */
    void openDoors(bool side, bool rear);

    /** @brief Закрывает все двери фургона. */
    void closeAllDoors();
    
    /** @return Статус боковой двери. */
    bool isSideDoorOpen() const;

    /** @return Статус задней двери. */
    bool isRearDoorOpen() const;
};

/**
 * @brief Транспорт на человеческой тяге (велосипед, тележка).
 */
class HumanPoweredVehicle : public Vehicle {
protected:
    double riderFatigue; ///< Уровень усталости водителя (0-100).

public:
    /** @brief Конструктор. */
    HumanPoweredVehicle(double capacity, double speed);

    /** @brief Снижает уровень усталости. @param minutes Время отдыха. */
    void rest(int minutes);

    /** @return true, если усталость выше 80%. */
    bool isRiderTooTired() const;

    /** @return Текущий уровень усталости. */
    double getRiderFatigue() const;

    /** @param fatigue Установить уровень усталости. */
    void setRiderFatigue(double fatigue);
};

/**
 * @brief Класс велосипеда для экспресс-доставки.
 */
class Bicycle : public HumanPoweredVehicle {
public:
    /** @brief Конструктор велосипеда. */
    Bicycle();

    /** @return Время в пути с учетом замедления при усталости. */
    double estimateTravelTime(double distance) const override;

    /** @brief Регистрация поездки с увеличением усталости. @throws RiderFatigueException Если усталость предельна. */
    void registerTravel(double distance) override;
};