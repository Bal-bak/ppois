#pragma once
#include <exception>
#include <string>

/**
 * @brief Базовый класс для всех исключений почтовой системы.
 */
class PostOfficeException : public std::exception {
protected:
    std::string message; ///< Сообщение об ошибке.
public:
    /** @param msg Текст ошибки. */
    explicit PostOfficeException(const std::string& msg) : message(msg) {}
    /** @return Текст ошибки в формате C-string. */
    const char* what() const noexcept override { return message.c_str(); }
};

/** @brief Ошибка: Некорректные данные. */
class InvalidDataException : public PostOfficeException {
public: explicit InvalidDataException(const std::string& msg) : PostOfficeException("Data Error: " + msg) {}
};

/** @brief Ошибка: Неверный трек-номер. */
class InvalidTrackingNumberException : public PostOfficeException {
public: explicit InvalidTrackingNumberException(const std::string& tr) : PostOfficeException("Invalid Track: " + tr) {}
};

/** @brief Ошибка: Попытка операции при закрытой смене. */
class ShiftClosedException : public PostOfficeException {
public: explicit ShiftClosedException() : PostOfficeException("Shift is closed!") {}
};

/** @brief Ошибка: Недостаточно средств на счету. */
class InsufficientFundsException : public PostOfficeException {
public: explicit InsufficientFundsException() : PostOfficeException("Insufficient funds!") {}
};

/** @brief Ошибка: Отрицательная сумма платежа. */
class NegativePaymentException : public PostOfficeException {
public: explicit NegativePaymentException() : PostOfficeException("Payment amount cannot be negative!") {}
};

/** @brief Ошибка: Хранилище (склад/постамат) переполнено. */
class StorageFullException : public PostOfficeException {
public: explicit StorageFullException(const std::string& msg) : PostOfficeException(msg + " is full!") {}
};

/** @brief Ошибка: Вес предмета превышает лимит оборудования. */
class OverweightItemException : public PostOfficeException {
public: explicit OverweightItemException(const std::string& msg) : PostOfficeException("Overweight: " + msg) {}
};

/** @brief Ошибка: Объект не найден в системе. */
class ItemNotFoundException : public PostOfficeException {
public: explicit ItemNotFoundException(const std::string& i) : PostOfficeException("Not Found: " + i) {}
};

/** @brief Ошибка: Перегруз транспортного средства. */
class VehicleOverloadException : public PostOfficeException {
public: explicit VehicleOverloadException() : PostOfficeException("Vehicle capacity exceeded!") {}
};

/** @brief Ошибка: Закончилось топливо. */
class FuelDepletedException : public PostOfficeException {
public: explicit FuelDepletedException() : PostOfficeException("Fuel depleted!") {}
};

/** @brief Ошибка: Отсутствует доступный водитель. */
class DriverUnavailableException : public PostOfficeException {
public: explicit DriverUnavailableException() : PostOfficeException("No driver available!") {}
};

/** @brief Ошибка: Недопустимый переход между статусами. */
class InvalidStatusTransitionException : public PostOfficeException {
public: explicit InvalidStatusTransitionException(const std::string& s) : PostOfficeException("Status Error: " + s) {}
};

/** @brief Ошибка: Попытка запустить пустой маршрут. */
class RouteEmptyException : public PostOfficeException {
public: explicit RouteEmptyException() : PostOfficeException("Cannot start route: No items to deliver!") {}
};

/** @brief Ошибка: Курьер/Велосипедист слишком устал. */
class RiderFatigueException : public PostOfficeException {
public: explicit RiderFatigueException() : PostOfficeException("Rider is too tired to continue!") {}
};