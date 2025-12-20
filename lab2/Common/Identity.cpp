#include "Identity.hpp"
#include <cctype>

bool PassportData::validateSeriesFormat() const {
        if (series.length() != 2) return false;
        for (char c : series) {
            if (!isalpha(c)) return false;
        }
        return true;
    }

    bool PassportData::validateNumberFormat() const {
        if (number.length() != 7) return false;
        for (char c : number) {
            if (!isdigit(c)) return false; 
        }

        return true;    
    }

    bool PassportData::validateIdFormat() const {
        if (idNumber.length() != 14) return false;

        for (int i = 0; i < 7; ++i) {
            if (!isdigit(idNumber[i])) return false;
        }

        if (!isalpha(idNumber[7])) return false;

        for (int i = 8; i < 11; ++i) {
            if (!isdigit(idNumber[i])) return false;
        }

        for (int i = 11; i < 13; ++i) {
            if (!isalpha(idNumber[i])) return false;
        }

        if (!isdigit(idNumber[13])) return false;

        return true;
    }

    PassportData::PassportData(std::string s, std::string n, std::string id, std::string issued, Date issuedD, Date expireD, std::string nat, std::string birthPl) 
        : series(s), number(n), idNumber(id), issuedBy(issued), dateOfIssue(issuedD), expireDate(expireD), nationality(nat), birthPlace(birthPl) {}

    PassportData::PassportData() 
        : PassportData("XX", "XXXXXXX", "DDDDDDCDDDCCD", "X", Date(1,1,2020), Date(1,1,2030), "X", "X") {}

    std::string PassportData::getFullNumber() const {
        return series + " " + number;
    }
    
    bool PassportData::isValidPassportData() const {
        return validateSeriesFormat() && validateNumberFormat() && validateIdFormat();
    }