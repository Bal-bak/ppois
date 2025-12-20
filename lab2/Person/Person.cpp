#include "Person.hpp"
#include <algorithm>

Person::Person(std::string name, std::string phone, std::string mail, PassportData pass, Address addr)
    : fullName(name), phoneNumber(phone), email(mail), passport(pass), address(addr) {
    if (name.empty()) throw InvalidDataException("Name cannot be empty");
}

bool Person::validateEmail() const {
    if (email.find('@') == std::string::npos || email.find('.') == std::string::npos) {
        return false;
    }
    return true;
}

std::string Person::getName() const { 
    return fullName; 
}

std::string Person::getPhoneNumber() const { 
    return phoneNumber; 
}

std::string Person::getEmail() const { 
    return email; 
}

Address Person::getAddress() const { 
    return address; 
}

PassportData Person::getPassport() const { 
    return passport; 
}


void Person::setPhoneNumber(const std::string& newPhone) {
    if (newPhone.length() < 7) throw InvalidDataException("Phone number too short");
    phoneNumber = newPhone;
}
void Person::setEmail(const std::string& newMail) { 
    email = newMail; 
}

void Person::setAddress(const Address& newAddr) { 
    address = newAddr; 
}



Customer::Customer(std::string name, std::string phone, std::string mail, PassportData passport, Address address)
    : Person(name, phone, mail, passport, address), loyaltyPoints(0), walletBalance(0.0), isBlocked(false) {}

void Customer::addLoyaltyPoints(int points) {
    if (!isBlocked && points > 0) loyaltyPoints += points;
}

void Customer::topUpWallet(double amount) {
    if (isBlocked) throw InvalidDataException("Account blocked");
    if (amount <= 0) throw InvalidDataException("Top up amount must be positive");
    walletBalance += amount;
}

void Customer::payFromWallet(double amount) {
    if (isBlocked) throw InvalidDataException("Account blocked");
    if (amount < 0) throw NegativePaymentException(); 
    if (walletBalance < amount) throw InsufficientFundsException(); 
    walletBalance -= amount;
}

void Customer::blockCustomer() { isBlocked = true; }

void Customer::receivePackage(std::string trackingNumber) {
    if (trackingNumber.empty()) throw InvalidTrackingNumberException("Empty");
    packageIds.push_back(trackingNumber);
}

int Customer::getLoyaltyPoints() const { 
    return loyaltyPoints; 
}

double Customer::getWalletBalance() const { 
    return walletBalance; 
}

bool Customer::getIsBlocked() const { 
    return isBlocked; 
}

const std::vector<std::string>& Customer::getPackageIds() const { 
    return packageIds; 
}

void Customer::setLoyaltyPoints(int points) { loyaltyPoints = points; }


Employee::Employee(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
                   int id, double sal, int exp, std::string dep)
    : Person(name, phone, mail, passport, address), employeeID(id), salary(sal), 
      experienceYears(exp), vacationDaysLeft(24), sickLeaveTaken(0), performanceRating(5.0), department(dep) {
    if (sal < 0) throw InvalidDataException("Negative salary");
}

std::string Employee::getRole() const { 
    return "Employee"; 
}

void Employee::increaseSalary(double percentage) {
    if (percentage < 0) throw InvalidDataException("Negative percentage");
    salary *= (1.0 + percentage / 100.0);
}

void Employee::requestVacation(int days) {
    if (days <= 0) throw InvalidDataException("Days must be positive");
    if (days > vacationDaysLeft) {
        throw InvalidDataException("Not enough vacation days left!");
    }
    vacationDaysLeft -= days;
}

void Employee::updateRating(double score) {
    if (score < 0 || score > 5) throw InvalidDataException("Rating must be 0-5");
    performanceRating = (performanceRating + score) / 2.0;
}

double Employee::calculateAnnualBonus() const {
    double baseBonus = salary * 0.1;
    if (performanceRating > 4.5) return baseBonus * 1.5;
    if (performanceRating < 3.0) return 0;
    return baseBonus;
}

int Employee::getID() const { 
    return employeeID; 
}

double Employee::getSalary() const { 
    return salary; 
}

int Employee::getExperienceYears() const { 
    return experienceYears; 
}

int Employee::getVacationDaysLeft() const { 
    return vacationDaysLeft; 
}

int Employee::getSickLeaveTaken() const { 
    return sickLeaveTaken; 
}

double Employee::getPerformanceRating() const { 
    return performanceRating; 
}

std::string Employee::getDepartment() const{
    return department;
}

void Employee::setSalary(double s) {
    if (s < 0) throw InvalidDataException("Negative salary");
    salary = s; 
}
void Employee::setVacationDaysLeft(int days) { 
    vacationDaysLeft = days; 
}

void Employee::setSickLeaveTaken(int days) { 
    sickLeaveTaken = days; 
}

bool Employee::isBusy() const { 
        return false; 
}