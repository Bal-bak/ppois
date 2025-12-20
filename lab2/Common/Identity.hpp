#pragma once
#include <string>
#include "Primitives.hpp"

/**
 * @brief Данные паспорта.
 */
class PassportData {
private:
    std::string series;      ///< Серия (2 буквы).
    std::string number;      ///< Номер (7 цифр).
    std::string idNumber;    ///< Личный номер (14 символов).
    std::string issuedBy;    ///< Кем выдан.
    Date dateOfIssue;        ///< Дата выдачи.
    Date expireDate;         ///< Срок действия.
    std::string nationality; ///< Гражданство.
    std::string birthPlace;  ///< Место рождения.
   
    /** @return true, если серия корректна. */
    bool validateSeriesFormat() const;
    /** @return true, если номер корректен. */
    bool validateNumberFormat() const;
    /** @return true, если личный номер соответствует маске. */
    bool validateIdFormat() const;

public:
    /** @brief Полный конструктор. */
    PassportData(std::string s, std::string n, std::string id, std::string issued, Date issuedD, Date expireD, std::string nat, std::string birthPl);

    /** @brief Конструктор по умолчанию. */
    PassportData();

    /** @return Серия и номер через пробел. */
    std::string getFullNumber() const;
    
    /** @brief Проверяет валидность всех полей формата. @return true, если все проверки пройдены. */
    bool isValidPassportData() const;
};