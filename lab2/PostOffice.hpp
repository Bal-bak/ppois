#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include "Common/Primitives.hpp"
#include "Person/Staff.hpp"
#include "Facilities/Facilities.hpp"
#include "Delivery/DeliveryRoute.hpp"
#include "Exceptions/Exceptions.hpp"


/**
 * @brief Главный класс почтового отделения.
 * @details Реализует паттерн Facade, объединяя все подсистемы управления.
 */
class PostOffice {
private:
    std::string name;           ///< Публичное название отделения.
    Address address;            ///< Физический адрес отделения.
    std::string contactPhone;   ///< Номер телефона для справок.
    bool isOpen;                ///< Статус: открыто ли отделение для клиентов.

    FinanceManager finance;       ///< Узел управления финансами.
    HRManager hr;                 ///< Узел управления персоналом.
    OperationsManager operations; ///< Узел управления складом и приемкой.
    FleetManager fleet;           ///< Узел управления автопарком.
    LogisticsManager logistics;   ///< Узел планирования маршрутов.

    int complaintCount;  ///< Счетчик поступивших жалоб.
    double officeRating; ///< Публичный рейтинг отделения.

    /** @brief Собирает объекты посылок со склада по списку треков. */
    std::vector<std::unique_ptr<MailItem>> collectCargo(const std::vector<std::string>& tracks);

    /** @brief Список всех активных маршрутов доставки в данный момент. */
    std::vector<std::unique_ptr<DeliveryRoute>> activeRoutes;

public:
    /** @brief Конструктор отделения. @throws InvalidDataException Если имя пустое. */
    PostOffice(std::string nameOfPostOffice, Address addressOfPostOffice, std::string phone);

    /** @brief Открывает отделение и запускает кассовую смену. */
    void openOffice(const Manager& manager);

    /** @brief Закрывает отделение, кассу и оплачивает счета. */
    void closeOffice();

    /** @brief Процедура одобрения операционных расходов менеджером. */
    void approveExpenses(Manager& boss);
    
    /** @brief Нанимает сотрудника в штат. */
    void hireEmployee(const Manager& boss, std::unique_ptr<Employee> emp);

    /** @brief Увольняет сотрудника по ID. @throws ItemNotFoundException. */
    void fireEmployee(const Manager& boss, int employeeId);

    /** @brief Приобретает транспортное средство для автопарка. */
    void buyVehicle(std::unique_ptr<Vehicle> vehicle);

    /** @return Контактный телефон отделения. */
    std::string getContactPhone() const;

    /**
     * @brief Основной процесс приема посылки от клиента.
     * @details Включает взвешивание, оплату, смену статуса и перемещение на склад.
     */
    void processOutgoingMail(Cashier& cashier, Customer& client, std::unique_ptr<MailItem> item);

    /** @brief Выдача посылки клиенту с проверкой адреса. */
    void handOutParcel(Customer& client, std::string trackNum);

    /** @brief Формирует и запускает процесс доставки группы посылок. */
    void startDeliveryRoute(const std::vector<std::string>& trackNumbers, std::string routeName, double distanceKm);

    /** @return Название отделения. */
    std::string getName() const;

    /** @return Объект адреса. */
    Address getAddress() const;

    /** @return true, если отделение работает. */
    bool isOfficeOpen() const;

    /** @return Текущий рейтинг. */
    double getRating() const;
    
    /** @return Ссылка на финансовый отдел. */
    const FinanceManager& getFinance() const;

    /** @return Ссылка на отдел кадров. */
    const HRManager& getHR() const;
};