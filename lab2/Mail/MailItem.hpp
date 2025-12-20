#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include "../Exceptions/Exceptions.hpp"
#include "../Common/Primitives.hpp"

/**
 * @brief Статусы жизненного цикла почтового отправления.
 */
enum class MailStatus { 
    Created,    ///< Создано в системе.
    InTransit,  ///< В пути.
    Arrived,    ///< Прибыло в пункт назначения.
    Delivered,  ///< Вручено получателю.
    Processed,  ///< Обработано в центре сортировки.
    Returned    ///< Возвращено отправителю.
};

/**
 * @brief Приоритет доставки.
 */
enum class Priority { 
    Standard, ///< Обычная доставка.
    High,     ///< Повышенный приоритет.
    Express   ///< Экспресс-доставка.
};

/**
 * @brief Абстрактный базовый класс для всех почтовых отправлений.
 */
class MailItem {
protected:
    std::string trackingNumber;      ///< Уникальный трек-номер.
    Address senderAddress;           ///< Адрес отправителя.
    Address receiverAddress;         ///< Адрес получателя.
    MailStatus status;               ///< Текущий статус отправления.
    double weight;                   ///< Вес в килограммах.
    bool paid;                       ///< Флаг оплаты услуги.
    Date creationDate;               ///< Дата создания записи.
    Priority priority;               ///< Приоритет доставки.
    std::vector<std::string> historyLog; ///< История изменений и перемещений.

    /** 
     * @brief Устанавливает новый статус и записывает это в историю.
     * @param newStatus Новый статус.
     */
    void setStatus(MailStatus newStatus); 

    /** 
     * @brief Проверяет, соответствует ли текущий статус ожидаемому.
     * @param expected Ожидаемый статус.
     * @throws InvalidStatusTransitionException Если статус не совпадает.
     */
    void ensureStatus(MailStatus expected) const;

    /** 
     * @brief Проверяет, входит ли статус в список разрешенных.
     * @param allowed Список разрешенных статусов.
     */
    void ensureAny(std::initializer_list<MailStatus> allowed) const;

public:
    /** @brief Конструктор по умолчанию. */
    MailItem() = default;

    /** 
     * @brief Конструктор со всеми параметрами.
     * @param track Трек-номер. @param sender Адрес отправителя. @param receiver Адрес получателя.
     * @param weight Вес. @param date Дата создания. @param prior Приоритет. @param pay Статус оплаты.
     */
    MailItem(std::string track, Address sender, Address receiver, double weight, Date date, Priority prior, bool pay);
    
    /** @brief Виртуальный деструктор. */
    virtual ~MailItem() = default;

    /**
     * @brief Чисто виртуальный метод расчета стоимости отправки.
     * @return Рассчитанная стоимость услуги.
     */
    virtual double calculateCost() const = 0; 
    
    /** @brief Переводит отправление в статус "В пути". */
    void send();

    /** @brief Переводит отправление в статус "Прибыло". */
    void arrive();

    /** @brief Переводит отправление в статус "Вручено". */
    void deliver();

    /** @brief Помечает отправление как утерянное (в данной версии логики не реализовано в .cpp). */
    void markLost();

    /** @brief Переводит отправление в статус "Возвращено". */
    void returnToSender();
    
    /**
     * @brief Добавляет запись в историю отслеживания.
     * @param event Описание события.
     */
    void addHistoryLog(const std::string& event);

    /** @brief Выводит всю историю перемещений в консоль. */
    void printHistory() const;

    /** @brief Помечает услугу как оплаченную. */
    void markPaid();

    /** @return Трек-номер. */
    std::string getTrackingNumber() const;

    /** @return Объект адреса отправителя. */
    Address getSenderAddress() const;

    /** @return Объект адреса получателя. */
    Address getReceiverAddress() const;

    /** @return Текущий статус отправления. */
    MailStatus getStatus() const;

    /** @return Вес в кг. */
    double getWeight() const;

    /** @return true, если услуга оплачена. */
    bool isPaid() const;

    /** @return Текущий приоритет. */
    Priority getPriority() const;

    /** @return Дата создания отправления. */
    Date getCreationDate() const;

    /** @return Стоимость страховки (в данной версии не реализовано в .cpp). */
    double getInsuranceCost() const;

    /** @param weight Новый вес в кг. */
    void setWeight(double weight); 

    /** @param priority Новый приоритет доставки. */
    void setPriority(Priority priority);

    /** @param address Новый адрес отправителя. */
    void setSenderAddress(const Address& address);

    /** @param address Новый адрес получателя. */
    void setReceiverAddress(const Address& address);
};