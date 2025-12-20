#include "Staff.hpp"
#include "../Delivery/DeliveryRoute.hpp" 
#include "../Transport/Vehicles.hpp"      
#include "../Facilities/Equipment.hpp"     
#include "../Exceptions/Exceptions.hpp"
#include <iostream>

Carrier::Carrier(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
        int id, double sal, int exp, std::string dep)
    : Employee(name, phone, mail, passport, address, id, sal, exp, dep), currentRoute(nullptr) {}

bool Carrier::isBusy() const {
    return currentRoute != nullptr;
}

void Carrier::completeRoute() {
    currentRoute = nullptr;
}

void Carrier::assignRoute(DeliveryRoute* route) {
    if (!route) throw InvalidDataException("Route is null");
    currentRoute = route;
}

void Carrier::startRoute() {
    if (!currentRoute) {
        throw RouteEmptyException(); 
    }
    
    currentRoute->processDelivery();
}

Postman::Postman(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
                 int id, double salary, int exp, int area)
    : Carrier(name, phone, mail, passport, address, id, salary, exp, "Delivery Dept"), 
      deliveryAreaCode(area), bagCapacity(15.0), deviceBatteryLevel(100.0), dailySteps(0) {}

std::string Postman::getRole() const { 
    return "Postman"; 
}

void Postman::assignRoute(DeliveryRoute* route) {
    Carrier::assignRoute(route); 
    route->assignCarrier(this);
}

void Postman::startRoute() {
    std::cout << "Postman " << fullName << " preparing bag...\n";
    
    if (deviceBatteryLevel < 10.0) {
         throw InvalidDataException("Battery low! Cannot start route.");
    }
    
    Carrier::startRoute();
}

void Postman::walkDistance(double km) {
    double batteryDrain = km * 2.0;
    if (deviceBatteryLevel < batteryDrain) {
         throw InvalidDataException("Battery low! Cannot walk.");
    }
    dailySteps += (int)(km * 1200);
    deviceBatteryLevel -= batteryDrain;
}

void Postman::chargeDevice() { 
    deviceBatteryLevel = 100.0; 
}

void Postman::printActivityReport() const {
    std::cout << "Steps: " << dailySteps << ", Battery: " << deviceBatteryLevel << "%\n";
}

int Postman::getDeliveryAreaCode() const { 
    return deliveryAreaCode; 
}

double Postman::getBagCapacity() const { 
    return bagCapacity; 
}

double Postman::getDeviceBatteryLevel() const { 
    return deviceBatteryLevel; 
}

int Postman::getDailySteps() const { 
    return dailySteps; 
}

void Postman::setBagCapacity(double cap) { 
    bagCapacity = cap; 
}

void Postman::executeMovement(double distance, Vehicle* /*vehicle*/) {
    this->walkDistance(distance); 
}

Manager::Manager(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
                 int id, double salary, int level, int exp)
    : Employee(name, phone, mail, passport, address, id, salary, exp, "Management"), 
      securityLevel(level), departmentBudget(5000.0), subordinatesCount(10) {}

std::string Manager::getRole() const { 
    return "Manager"; 
}

void Manager::openShift() {
    std::cout << "Manager " << fullName << " opened the office.\n";
}

void Manager::approveExpense(double amount) {
    if (amount < 0) throw NegativePaymentException();
    if (amount > departmentBudget) {
        throw InsufficientFundsException(); 
    }
    departmentBudget -= amount;
    std::cout << "Approved " << amount << ". Budget left: " << departmentBudget << "\n";
}

void Manager::holdMeeting() {
    std::cout << "Meeting held for " << subordinatesCount << " people.\n";
}

int Manager::getSecurityLevel() const { 
    return securityLevel; 
}

double Manager::getDepartmentBudget() const { 
    return departmentBudget; 
}

int Manager::getSubordinatesCount() const { 
    return subordinatesCount; 
}

void Manager::setDepartmentBudget(double budget) { 
    departmentBudget = budget; 
}


Driver::Driver(std::string name, std::string phone, std::string mail, PassportData passport, Address address, 
               int id, double sal, int exp, std::string category, Vehicle* vehicle)
    : Carrier(name, phone, mail, passport, address, id, sal, exp, "Logistics"), 
      licenseCategory(category), licenseExpiryDate(1, 1, 2030), 
      penaltyPoints(0), medicalCheckPassed(true), myVehicle(vehicle) {}

std::string Driver::getRole() const { 
    return "Driver"; 
}

void Driver::assignRoute(DeliveryRoute* route) {
    Carrier::assignRoute(route); 
    route->assignCarrier(this); 
    if(myVehicle) route->assignVehicle(myVehicle); 
}

void Driver::startRoute() {

    if (!medicalCheckPassed) throw DriverUnavailableException(); 
    if (penaltyPoints >= 10) throw DriverUnavailableException();

    Carrier::startRoute();
}

void Driver::addPenalty(int points) {
    penaltyPoints += points;
    if (penaltyPoints >= 12) std::cout << "License suspended!\n";
}

void Driver::passMedicalCheck() { medicalCheckPassed = true; }


std::string Driver::getLicenseCategory() const { 
    return licenseCategory; 
}

Date Driver::getLicenseExpiryDate() const { 
    return licenseExpiryDate; 
}

int Driver::getPenaltyPoints() const { 
    return penaltyPoints; 
}

bool Driver::isMedicalCheckPassed() const { 
    return medicalCheckPassed; 
}

void Driver::setVehicle(Vehicle* vehicle) { 
    myVehicle = vehicle; 
}

void Driver::executeMovement(double distance, Vehicle* vehicle) {
    if (!vehicle) throw FuelDepletedException();
    vehicle->registerTravel(distance);
}

Cashier::Cashier(std::string name, std::string phone, std::string mail, PassportData passport, Address address,
                 int id, double salary, int exp, int deskNumber)
    : Employee(name, phone, mail, passport, address, id, salary, exp, "Sales"),
      cashDeskNumber(deskNumber), shiftOpen(false), errorsMade(0), cashCollected(0.0) {}

std::string Cashier::getRole() const { 
    return "Cashier"; 
}

void Cashier::openShift() {
    shiftOpen = true;
    cashCollected = 0.0;
}

void Cashier::closeShift() {
    shiftOpen = false;
}

double Cashier::handoverCash() {
    double amount = cashCollected;
    cashCollected = 0;
    return amount;
}

void Cashier::acceptPayment(CashRegister& reg, double amount) {
    if (!shiftOpen) {
        throw ShiftClosedException();
    }
    try {
        reg.acceptPayment(amount, fullName);
        cashCollected += amount;
    } catch (const PostOfficeException&) {
        errorsMade++;
        throw;
    }
}


int Cashier::getCashDeskNumber() const { 
    return cashDeskNumber; 
}

bool Cashier::isShiftOpen() const { 
    return shiftOpen; 
}

int Cashier::getErrorsMade() const { 
    return errorsMade; 
}

double Cashier::getCashCollected() const { 
    return cashCollected; 
}