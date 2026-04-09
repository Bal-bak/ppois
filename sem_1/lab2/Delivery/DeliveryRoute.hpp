#pragma once
#include <vector>
#include <memory>
#include "../Common/Primitives.hpp"
#include "../Mail/MailItem.hpp" 

class Carrier;
class Vehicle;

/** @brief Перечисление состояний маршрута. */
enum class RouteStatus { Planned, InProgress, Completed, Cancelled };

/**
 * @brief Класс маршрута доставки.
 */
class DeliveryRoute {
private:
    std::string routeId;                          ///< ID маршрута
    std::vector<Address> stops;                   ///< Список остановок
    std::vector<std::unique_ptr<MailItem>> items; ///< Груз на борту
    Carrier* assignedCarrier;                   ///< Назначенный сотрудник
    Vehicle* assignedVehicle;                     ///< Назначенный транспорт
    double totalDistance;                         ///< Общая дистанция (км)
    double estimatedTime;                         ///< Ожидаемое время (ч)
    RouteStatus status;                           ///< Текущий статус
    bool express;                                 ///< Флаг экспресс-доставки
    Date creationDate;                            ///< Дата создания маршрута

public:
    /** @param id Идентификатор. @param date Дата создания. */
    DeliveryRoute(std::string id, Date date);

    /** @param emp Указатель на сотрудника. */
    void assignCarrier(Carrier* emp);
    /** @param vehicle Указатель на машину. */
    void assignVehicle(Vehicle* vehicle);
    /** @brief Добавить точку на карте. @param address Адрес. @param distanceFromPrev Расстояние от прошлой точки. */
    void addStop(const Address& address, double distanceFromPrev);
    /** @brief Погрузить посылку. @param item Умный указатель на посылку. */
    void addMailItem(std::unique_ptr<MailItem> item);
    
    /** @brief Выполнить доставку (основная логика перемещения). */
    void processDelivery();
    /** @brief Рассчитывает время. @return Ожидаемое время в часах. */
    double calculateEstimatedTime();
    
    /** @return ID маршрута. */
    std::string getRouteId() const;
    /** @return Количество посылок. */
    int getItemCount() const;
    /** @return Общий километраж. */
    double getTotalDistance() const;
    /** @return Статус маршрута. */
    RouteStatus getStatus() const;
    /** @brief Выгрузить все посылки. @return Вектор перемещенных объектов. */
    std::vector<std::unique_ptr<MailItem>> unloadItems();
    /** @brief Включить ускоренную доставку. */
    void enableExpress();
};