#include "Equipment.hpp"

Receipt::Receipt(const Date& d, double sum, const std::string& cashier, bool digital)
    : date(d), amount(sum), cashierName(cashier), isDigital(digital) {
    transactionId = "TX-" + std::to_string((int)sum) + cashier.substr(0, 1);
}

void Receipt::print() const {
    std::cout << "--- RECEIPT ---\nID: " << transactionId << "\nSum: " << amount << "\n---------------\n";
}

void Receipt::sendToEmail(const std::string& email) {
    if (isDigital) std::cout << "Sent to " << email << "\n";
}

std::string Receipt::getTransactionId() const { 
    return transactionId; 
}

double Receipt::getAmount() const { 
    return amount; 
}

ElectronicScale::ElectronicScale() 
    : maxWeightLimit(50.0), precision(0.01), tareWeight(0.0), isCalibrated(true), batteryLevel(100.0) {}

void ElectronicScale::setTare(double weight) {
    if (weight < 0) throw InvalidDataException("Tare cannot be negative");
    tareWeight = weight;
}

void ElectronicScale::calibrate() { 
    isCalibrated = true; 
}

double ElectronicScale::weighItem(const MailItem& item) {
    if (!isCalibrated) throw InvalidDataException("Scale not calibrated");
    if (batteryLevel < 1.0) throw InvalidDataException("Low battery");

    batteryLevel -= 0.1;
    double netWeight = item.getWeight() - tareWeight;

    if (netWeight > maxWeightLimit) {

        throw OverweightItemException("Electronic scale");
    }
    if (netWeight <= 0) throw InvalidDataException("Weight is zero or negative");

    return netWeight;
}

double ElectronicScale::getBatteryLevel() const { 
    return batteryLevel; 
}

bool ElectronicScale::getIsCalibrated() const { 
    return isCalibrated; 
}

CashRegister::CashRegister() 
    : currentShiftBalance(0.0), transactionCount(0), shiftOpen(false), 
      currentDate(16, 12, 2025), paperRollPercentage(100), 
      maxCashLimit(5000.0), serialNumber("CR-2025-X01") {}

void CashRegister::openShift() { 
    shiftOpen = true; 
}

double CashRegister::closeShift() {
    if (!shiftOpen) throw ShiftClosedException();
    double revenue = currentShiftBalance;
    currentShiftBalance = 0;
    shiftOpen = false;
    return revenue;
}

Receipt CashRegister::acceptPayment(double amount, const std::string& cashierName) {
    if (!shiftOpen) throw ShiftClosedException();
    if (amount <= 0) throw NegativePaymentException(); 
    
    if (paperRollPercentage <= 0) {
        throw InvalidDataException("Printer Out of Paper");
    }

    currentShiftBalance += amount;
    transactionCount++;
    paperRollPercentage--;

    return Receipt(currentDate, amount, cashierName);
}

void CashRegister::replacePaperRoll() { paperRollPercentage = 100; }
void CashRegister::printZReport() const {
    std::cout << "Z-Report: " << transactionCount << " txns, Total: " << currentShiftBalance << "\n";
}

bool CashRegister::isShiftOpen() const { 
    return shiftOpen; 
}

double CashRegister::getBalance() const { 
    return currentShiftBalance; 
}

int CashRegister::getPaperRollPercentage() const { 
    return paperRollPercentage; 
}

std::string CashRegister::getSerialNumber() const { 
    return serialNumber; 
}

Box::Box(Dimensions dim, double p, std::string mat) 
    : dimensions(dim), price(p), material(mat), isRecyclable(true) {
    if (p < 0) throw InvalidDataException("Price cannot be negative");
}

double Box::getPrice() const { 
    return price; 
}

Dimensions Box::getSize() const { 
    return dimensions; 
}

std::string Box::getMaterial() const { 
    return material; 
}

std::string Box::getEcoInfo() const { 
    return material + (isRecyclable ? " (Recyclable)" : ""); 
}