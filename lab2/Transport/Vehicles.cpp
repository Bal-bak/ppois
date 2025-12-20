#include "Vehicles.hpp"
#include <cmath>

Vehicle::Vehicle(double capacity, double speed)
    : maxCapacity(capacity), currentLoad(0), averageSpeed(speed),
      totalMileage(0), technicalCondition(100.0), lastServiceDate(15, 9, 2025), isBusy(false) {
    
    if (capacity <= 0) throw InvalidDataException("Capacity must be positive");
    if (speed < 0) throw InvalidDataException("Speed cannot be negative");
}

bool Vehicle::loadCargo(double weight) {
    if (weight < 0) throw InvalidDataException("Cannot load negative weight");
    if (weight == 0) return false;
    
    if (currentLoad + weight > maxCapacity) {
        throw VehicleOverloadException();
    }
    currentLoad += weight;
    return true;
}

void Vehicle::unloadAll() {
    currentLoad = 0;
}

double Vehicle::estimateTravelTime(double distance) const {
    if (averageSpeed <= 0) return 0;
    return distance / averageSpeed;
}

bool Vehicle::canCoverDistance(double distance) const{
    return true;
};

void Vehicle::registerTravel(double distance) {
    if (distance < 0) throw InvalidDataException("Distance cannot be negative");
    
    totalMileage += distance;
    technicalCondition -= (distance * 0.05);
    if (technicalCondition < 0) technicalCondition = 0;

}

bool Vehicle::isMaintenanceNeeded() const {
    return technicalCondition < 50.0 || totalMileage > 10000.0;
}

void Vehicle::performMaintenance() {
    technicalCondition = 100.0;
    totalMileage = 0; 
    
}

double Vehicle::getMaxCapacity() const { 
    return maxCapacity; 
}

double Vehicle::getCurrentLoad() const { 
    return currentLoad;
}

double Vehicle::getAverageSpeed() const { 
    return averageSpeed; 
}

double Vehicle::getTotalMileage() const { 
    return totalMileage; 
}

double Vehicle::getTechnicalCondition() const { 
    return technicalCondition; 
}

Date Vehicle::getLastServiceDate() const { 
    return lastServiceDate; 
}

bool Vehicle::getIsBusy() const { 
    return isBusy; 
}


void Vehicle::setBusy(bool status) { 
    isBusy = status; 
}

void Vehicle::setAverageSpeed(double speed) {
    if (speed < 0) throw InvalidDataException("Speed cannot be negative");
    averageSpeed = speed;
}



MotorVehicle::MotorVehicle(double capacity, double speed, std::string plate, double consumption, double tankCap, std::string fuel)
    : Vehicle(capacity, speed), licensePlate(plate), fuelConsumption(consumption), 
      tankCapacity(tankCap), fuelType(fuel) {
    
    if (plate.empty()) throw InvalidDataException("License plate required");
    fuelLevel = tankCap / 2.0;
}

std::string MotorVehicle::getFuelType() const { 
    return fuelType; 
}

void MotorVehicle::refuel(double amount) {
    if (amount <= 0) throw InvalidDataException("Refuel amount must be positive");
    if (fuelLevel + amount > tankCapacity) {
        fuelLevel = tankCapacity;
    } else {
        fuelLevel += amount;
    }
}

bool MotorVehicle::canCoverDistance(double distance) const {
    double requiredFuel = (distance / 100.0) * fuelConsumption;
    return requiredFuel <= fuelLevel;
}

void MotorVehicle::registerTravel(double distance) {
    double requiredFuel = (distance / 100.0) * fuelConsumption;
    
    if (requiredFuel > fuelLevel) {
        throw FuelDepletedException();
    }
    
    fuelLevel -= requiredFuel;
    Vehicle::registerTravel(distance);
}


std::string MotorVehicle::getLicensePlate() const { 
    return licensePlate; 
}

double MotorVehicle::getFuelLevel() const { 
    return fuelLevel; 
}

double MotorVehicle::getFuelConsumption() const { 
    return fuelConsumption; 
}

double MotorVehicle::getTankCapacity() const { 
    return tankCapacity; 
}

void MotorVehicle::setLicensePlate(const std::string& plate) {
    if(plate.empty()) throw InvalidDataException("Empty plate");
    licensePlate = plate;
}



Truck::Truck(std::string plate, double capacity, bool trailer)
    : MotorVehicle(capacity, 60.0, plate, 25.0, 100.0), hasTrailer(trailer) {}

bool Truck::getHasTrailer() const { 
    return hasTrailer; 
}

void Truck::setHasTrailer(bool trailer) { 
    hasTrailer = trailer; 
}


Van::Van(std::string plate)
    : MotorVehicle(800.0, 50.0, plate, 12.0, 70.0, "Petrol"), sideDoorOpen(false), rearDoorOpen(false) {}

void Van::openDoors(bool side, bool rear) {    
    sideDoorOpen = side;
    rearDoorOpen = rear;
}

void Van::closeAllDoors() {
    sideDoorOpen = false;
    rearDoorOpen = false;   
}

bool Van::isSideDoorOpen() const { 
    return sideDoorOpen; 
}
bool Van::isRearDoorOpen() const { 
    return rearDoorOpen; 
}



HumanPoweredVehicle::HumanPoweredVehicle(double capacity, double speed)
    : Vehicle(capacity, speed), riderFatigue(0.0) {}

void HumanPoweredVehicle::rest(int minutes) {
    if (minutes < 0) throw InvalidDataException("Rest time cannot be negative");
    riderFatigue -= minutes * 0.5;
    if (riderFatigue < 0) riderFatigue = 0;
}

bool HumanPoweredVehicle::isRiderTooTired() const {
    return riderFatigue > 80.0;
}

double HumanPoweredVehicle::getRiderFatigue() const { 
    return riderFatigue; 
}

void HumanPoweredVehicle::setRiderFatigue(double fatigue) {
    if(fatigue < 0 || fatigue > 100) throw InvalidDataException("Fatigue must be 0-100");
    riderFatigue = fatigue;
}


Bicycle::Bicycle() : HumanPoweredVehicle(15.0, 15.0) {}

double Bicycle::estimateTravelTime(double distance) const {
    double baseTime = Vehicle::estimateTravelTime(distance);
    if (riderFatigue > 50.0) {
        return baseTime * 1.5;
    }
    return baseTime;
}

void Bicycle::registerTravel(double distance) {
    if (isRiderTooTired()) {
        throw RiderFatigueException();
    }
    
    riderFatigue += distance * 2.0;
    if (riderFatigue > 100) riderFatigue = 100;
    
    Vehicle::registerTravel(distance);
}