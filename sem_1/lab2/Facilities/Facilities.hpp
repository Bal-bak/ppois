#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "../Person/Staff.hpp"
#include "../Transport/Vehicles.hpp"
#include "Storage.hpp"
#include "Equipment.hpp"
#include "../Mail/MailItem.hpp"
#include "../Exceptions/Exceptions.hpp"

/**
 * @brief Управляет бюджетом и финансовыми операциями отделения.
 */
class FinanceManager {
private:
    CashRegister cashRegister; ///< Кассовый аппарат под управлением менеджера.
    double operationalBudget;  ///< Текущий бюджет отделения.
    double monthlyRentCost;    ///< Стоимость ежемесячной аренды.
    double electricityCost;    ///< Стоимость коммунальных услуг.

public:
    /** @brief Конструктор с начальным бюджетом. */
    FinanceManager(double budget = 10000.0);

    /** @brief Обрабатывает оплату услуг клиентом. Пополняет бюджет на 10% от суммы (комиссия). */
    void processPayment(Customer& client, double amount, const std::string& cashierName);

    /** @brief Списывает стоимость аренды и услуг из бюджета. @throws InsufficientFundsException Если денег нет. */
    void payUtilityBills();

    /** @return Общая сумма активов (бюджет + касса). */
    double getTotalAssets() const;
    
    /** @return Ссылка на объект кассы. */
    CashRegister& getCashRegister(); 
};

/**
 * @brief Управляет персоналом: найм, увольнение, поиск свободных кадров.
 */
class HRManager {
private:
    std::vector<std::unique_ptr<Employee>> staff; ///< Список всех нанятых сотрудников.

public:
    /** @brief Нанимает сотрудника в штат. @throws InvalidDataException Если передан null. */
    void hireEmployee(std::unique_ptr<Employee> employee);
    
    /** @brief Увольняет сотрудника по ID. @throws ItemNotFoundException Если ID не найден. @throws InvalidStatusTransitionException Если он занят. */
    void fireEmployee(int employeeId); 

    /** @return Указатель на сотрудника или nullptr. */
    Employee* findEmployeeById(int id) const;
    
    /** @return Первый свободный сотрудник с заданной ролью. */
    Employee* findAvailableEmployee(const std::string& role);
    
    /** @return Текущий размер штата. */
    size_t getStaffCount() const;
};

/**
 * @brief Управляет складскими операциями и приемкой.
 */
class OperationsManager {
private:
    Warehouse warehouse;   ///< Склад под управлением менеджера.
    ElectronicScale scale; ///< Весы для приемки почты.

public:
    /** @brief Взвешивает предмет и проверяет склад. @return Рассчитанная стоимость. */
    double prepareItemForDispatch(MailItem& item);
    
    /** @brief Помещает предмет на хранение. */
    void storeItem(std::unique_ptr<MailItem> item);
    
    /** @brief Извлекает предмет со склада. @return Умный указатель на предмет. */
    std::unique_ptr<MailItem> retrieveItem(const std::string& trackNum);

    /** @return Ссылка на склад. */
    Warehouse& getWarehouse();
};

/**
 * @brief Управляет автопарком отделения.
 */
class FleetManager {
private:
    std::vector<std::unique_ptr<Vehicle>> vehicles; ///< Список всех транспортных средств.

public:
    /** @brief Добавляет транспорт в гараж. */
    void addVehicle(std::unique_ptr<Vehicle> vehicle);

    /** @return Подходящий свободный транспорт. @throws ItemNotFoundException Если подходящих нет. */
    Vehicle* getSuitableVehicle(double cargoWeight, double distance);
    
    /** @brief Освобождает транспорт после рейса. */
    void releaseVehicle(Vehicle* vehicle);
    
    /** @brief Проводит ТО и заправку всех машин в парке. */
    void serviceAllVehicles();

    /** @return Количество машин в автопарке. */
    size_t getFleetSize() const;
};

/**
 * @brief Сортировочный центр для массовой обработки посылок.
 */
class SortingCenter {
private:
    std::string name;      ///< Название центра.
    int capacityPerHour;   ///< Пропускная способность.

public:
    /** @brief Конструктор центра. */
    SortingCenter(std::string curname, int cap);
    
    /** @brief Массовая обработка посылок (смена статуса на "Отправлено"). */
    void processBatch(std::vector<std::unique_ptr<MailItem>>& batch);
    
    /** @return Название центра. */
    std::string getName() const;
};

/**
 * @brief Организует логистику, связывая заказы, людей и транспорт.
 */
class LogisticsManager {
private:
    HRManager* hr;      ///< Ссылка на HR для назначения сотрудников.
    FleetManager* fleet; ///< Ссылка на Fleet для назначения транспорта.

    /** @brief Пытается назначить почтальона на легкий маршрут (<10кг). */
    bool dispatchPostman(std::vector<std::unique_ptr<MailItem>>& cargo, 
                         std::unique_ptr<DeliveryRoute>& route);

    /** @brief Назначает водителя и машину на маршрут. */
    void dispatchDriver(std::vector<std::unique_ptr<MailItem>>& cargo, 
                        std::unique_ptr<DeliveryRoute>& route, double dist);

public:
    /** @brief Конструктор менеджера логистики. */
    LogisticsManager(HRManager* hm, FleetManager* fm);
    
    /** 
     * @brief Создает и настраивает маршрут доставки.
     * @param cargo Список посылок. @param routeName Имя маршрута. @param distance Дистанция.
     * @return Укомплектованный объект маршрута.
     */
    std::unique_ptr<DeliveryRoute> organizeDelivery(
        std::vector<std::unique_ptr<MailItem>>& cargo, 
        std::string routeName, double distance );
};