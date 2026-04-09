#pragma once
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include "../Mail/MailItem.hpp"
#include "../Exceptions/Exceptions.hpp"

/**
 * @brief Класс полки на складе для хранения посылок.
 */
class Shelf {
private:
    std::string sectionId;                        ///< Идентификатор полки/секции.
    double maxWeight;                             ///< Лимит веса для данной полки.
    double currentWeight;                         ///< Текущий суммарный вес предметов на полке.
    std::vector<std::unique_ptr<MailItem>> items; ///< Список указателей на посылки.

public:
    /** @brief Конструктор полки. @param id Идентификатор. @param maxW Лимит веса. */
    Shelf(std::string id, double maxW);

    /** @brief Проверяет, хватит ли лимита веса для нового предмета. @return true если место есть. */
    bool hasSpace(double itemWeight) const;
    
    /** @brief Размещает посылку на полке. @throws OverweightItemException Если лимит превышен. */
    void putItem(std::unique_ptr<MailItem> item);
    
    /** @brief Ищет и извлекает посылку с полки. @param trackNum Трек-номер. @return Посылка или nullptr. */
    std::unique_ptr<MailItem> takeItem(std::string trackNum);

    /** @return ID секции. */
    std::string getSectionId() const;
    
    /** @return Оставшийся свободный вес (кг). */
    double getFreeWeight() const;
};

/**
 * @brief Класс склада почтового отделения.
 */
class Warehouse {
private:
    std::vector<Shelf> shelves; ///< Список всех полок на складе.
    double totalMaxCapacity;    ///< Общая проектная вместимость склада.

public:
    /** @brief Конструктор склада (инициализирует стандартный набор полок). */
    Warehouse();
    
    /** @return Общая вместимость в кг. */
    double getTotalMaxCapacity() const;
    
    /** @brief Размещает посылку на первую подходящую полку. @throws StorageFullException Если места нет нигде. */
    void storeItem(std::unique_ptr<MailItem> item); 
    
    /** @brief Поиск посылки по всем полкам склада. @return Умный указатель на предмет. @throws ItemNotFoundException. */
    std::unique_ptr<MailItem> findAndRetrieve(std::string trackNum); 
    
    /** @brief Проверяет наличие свободного веса хотя бы на одной полке. */
    bool canAccommodate(double weight) const;
};

/**
 * @brief Класс постамата (автоматизированной системы выдачи).
 */
class Postomat {
private:
    int id;                                         ///< Номер постамата.
    int totalCells;                                 ///< Общее количество ячеек.
    std::map<int, std::unique_ptr<MailItem>> cells; ///< Соответствие: Код доступа -> Посылка.
    int nextCode;                                   ///< Генератор кодов доступа.

public:
    /** @brief Конструктор постамата. @param currentId Номер. @param count Кол-во ячеек. */
    Postomat(int currentId, int count);

    /** 
     * @brief Загружает посылку в свободную ячейку. 
     * @return Сгенерированный код для получения. 
     * @throws StorageFullException Если ячеек не осталось.
     * @throws InvalidDataException Если предмет слишком тяжелый для постамата (>20кг).
     */
    int loadPackage(std::unique_ptr<MailItem> item);
    
    /** @brief Выдает посылку по коду доступа. @param code Код. @return Посылка. @throws InvalidDataException Если код неверен. */
    std::unique_ptr<MailItem> pickUp(int code);

    /** @return Количество свободных ячеек. */
    int getFreeCellsCount() const;
};