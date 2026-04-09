#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "../Common/Identity.hpp"  
#include "../Common/Primitives.hpp"
#include "../Exceptions/Exceptions.hpp" 

/**
 * @brief Базовый класс для представления физического лица.
 */
class Person {
protected:
    std::string fullName;    ///< Полное имя (ФИО).
    std::string phoneNumber; ///< Контактный номер телефона.
    std::string email;       ///< Адрес электронной почты.
    PassportData passport;   ///< Паспортные данные человека.
    Address address;         ///< Почтовый адрес проживания.

public:
    /** @brief Конструктор по умолчанию. */
    Person() = default;

    /** 
     * @brief Конструктор с инициализацией всех данных.
     * @param name ФИО. @param phone Телефон. @param mail Почта. @param pass Паспорт. @param addr Адрес.
     */
    Person(std::string name, std::string phone, std::string mail, PassportData pass, Address addr);
    
    /** @brief Виртуальный деструктор. */
    virtual ~Person() = default;

    /** 
     * @brief Проверяет корректность формата email (наличие @ и точки).
     * @return true, если формат верен. 
     */
    bool validateEmail() const;
    
    /** @return Полное имя человека. */
    std::string getName() const;

    /** @return Номер телефона. */
    std::string getPhoneNumber() const;

    /** @return Адрес электронной почты. */
    std::string getEmail() const;

    /** @return Объект адреса. */
    Address getAddress() const;

    /** @return Объект паспортных данных. */
    PassportData getPassport() const;

    /** @param newPhone Новый номер телефона. @throws InvalidDataException если номер слишком короткий. */
    void setPhoneNumber(const std::string& newPhone);

    /** @param newMail Новый адрес почты. */
    void setEmail(const std::string& newMail);

    /** @param newAddr Новый объект адреса. */
    void setAddress(const Address& newAddr);
};


/**
 * @brief Класс клиента почтового отделения. Имеет кошелек и систему лояльности.
 */
class Customer : public Person {
private:
    int loyaltyPoints;                  ///< Накопленные баллы лояльности.
    double walletBalance;               ///< Текущий баланс внутреннего кошелька.
    bool isBlocked;                     ///< Флаг блокировки аккаунта.
    std::vector<std::string> packageIds; ///< Список трек-номеров посылок клиента.
    Date registrationDate;              ///< Дата регистрации клиента.

public:
    /** @brief Конструктор клиента. */
    Customer(std::string name, std::string phone, std::string mail, PassportData passport, Address address);

    /** @brief Начисляет баллы лояльности. @param points Количество баллов. */
    void addLoyaltyPoints(int points);

    /** @brief Пополняет баланс кошелька. @param amount Сумма пополнения. */
    void topUpWallet(double amount);

    /**
     * @brief Списывает средства из кошелька клиента.
     * @param amount Сумма к оплате.
     * @throws InsufficientFundsException Если баланс меньше суммы.
     * @throws NegativePaymentException Если сумма отрицательна.
     */
    void payFromWallet(double amount); 

    /** @brief Устанавливает статус блокировки аккаунта. */
    void blockCustomer();

    /** @brief Добавляет трек-номер в историю клиента при получении. @param trackingNumber Номер посылки. */
    void receivePackage(std::string trackingNumber);

    /** @return Текущее количество баллов лояльности. */
    int getLoyaltyPoints() const;

    /** @return Остаток средств на балансе. */
    double getWalletBalance() const;

    /** @return true, если клиент заблокирован. */
    bool getIsBlocked() const;

    /** @return Список всех трек-номеров, связанных с клиентом. */
    const std::vector<std::string>& getPackageIds() const; 

    /** @return Дата регистрации клиента. */
    Date getRegistrationDate() const;

    /** @param points Установить конкретное значение баллов. */
    void setLoyaltyPoints(int points);
};

/**
 * @brief Базовый класс для всех сотрудников почты.
 */
class Employee : public Person  {
protected:
    int employeeID;           ///< Уникальный табельный номер.
    double salary;            ///< Текущий оклад сотрудника.
    std::string department;   ///< Отдел, в котором работает сотрудник.
    int experienceYears;      ///< Стаж работы (в годах).
    int vacationDaysLeft;     ///< Количество оставшихся дней отпуска.
    int sickLeaveTaken;       ///< Количество дней, проведенных на больничном.
    double performanceRating; ///< Рейтинг эффективности (от 0 до 5).

public:
    /** @brief Конструктор сотрудника. */
    Employee(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
             int id, double sal, int exp, std::string dep = "General");

    /** @return Название роли сотрудника (по умолчанию "Employee"). */
    virtual std::string getRole() const; 
    
    /** @brief Увеличивает оклад на заданный процент. @param percentage Процент повышения. */
    void increaseSalary(double percentage);

    /** @brief Оформляет отпуск. @param days Количество дней. @throws InvalidDataException Если дней недостаточно. */
    void requestVacation(int days); 

    /** @brief Обновляет рейтинг эффективности. @param score Новая оценка (0-5). */
    void updateRating(double score);

    /** @brief Рассчитывает годовой бонус на основе рейтинга и зарплаты. @return Сумма бонуса. */
    double calculateAnnualBonus() const;

    /**
     * @brief Виртуальный метод проверки занятости.
     * @return true, если сотрудник занят выполнением задачи.
     */
    virtual bool isBusy() const;

    /** @return Табельный номер. */
    int getID() const;

    /** @return Текущая зарплата. */
    double getSalary() const;

    /** @return Стаж работы. */
    int getExperienceYears() const;

    /** @return Остаток отпуска. */
    int getVacationDaysLeft() const;

    /** @return Дней больничного. */
    int getSickLeaveTaken() const;

    /** @return Текущий рейтинг (0.0 - 5.0). */
    double getPerformanceRating() const;

    /** @return Название отдела. */
    std::string getDepartment() const;

    /** @param s Новое значение оклада. */
    void setSalary(double s);

    /** @param days Установить остаток дней отпуска. */
    void setVacationDaysLeft(int days);

    /** @param days Установить количество дней больничного. */
    void setSickLeaveTaken(int days);
};