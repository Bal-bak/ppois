#include "Facilities.hpp"
#include "../Delivery/DeliveryRoute.hpp"


FinanceManager::FinanceManager(double budget) 
    : operationalBudget(budget), monthlyRentCost(500.0), electricityCost(100.0) {}

void FinanceManager::processPayment(Customer& client, double amount, const std::string& cashierName) {
    
    client.payFromWallet(amount);
    
    cashRegister.acceptPayment(amount, cashierName);
    
    operationalBudget += (amount * 0.1); 
}

void FinanceManager::payUtilityBills() {
    double total = monthlyRentCost + electricityCost;
    if (operationalBudget < total) {
        throw InsufficientFundsException(); 
    }
    operationalBudget -= total;
}

double FinanceManager::getTotalAssets() const { 
    return operationalBudget + cashRegister.getBalance(); 
}

CashRegister& FinanceManager::getCashRegister() { 
    return cashRegister; 
}

void HRManager::hireEmployee(std::unique_ptr<Employee> employee) {
    if (!employee) throw InvalidDataException("Null employee");
    staff.push_back(std::move(employee));
}

void HRManager::fireEmployee(int employeeId) {
    auto it = std::find_if(staff.begin(), staff.end(), 
        [employeeId](const std::unique_ptr<Employee>& emp) {
            return emp->getID() == employeeId;
        });

    if (it == staff.end()) {
        throw ItemNotFoundException("Employee ID: " + std::to_string(employeeId));
    }

    if ((*it)->isBusy()) {
        throw InvalidStatusTransitionException(
            "Cannot fire employee " + (*it)->getName() + " because they are assigned to an active Route!"
        );
    }
    
    staff.erase(it);
}

Employee* HRManager::findEmployeeById(int id) const {
    for(auto& emp : staff) {
        if(emp->getID() == id) return emp.get();
    }
    return nullptr;
}

Employee* HRManager::findAvailableEmployee(const std::string& role) {
    for(auto& emp : staff) {
        
        if(emp->getRole() == role) return emp.get();
    }
    return nullptr;
}

size_t HRManager::getStaffCount() const { 
    return staff.size(); 
}

double OperationsManager::prepareItemForDispatch(MailItem& item) {
    
    double realWeight = scale.weighItem(item); 
    
    
    if (realWeight != item.getWeight()) {
        item.setWeight(realWeight); 
    }
    
    if (!warehouse.canAccommodate(item.getWeight())) {
        throw StorageFullException("warehouse");
    }
    
    return item.calculateCost();
}

void OperationsManager::storeItem(std::unique_ptr<MailItem> item) {
    warehouse.storeItem(std::move(item));
}

std::unique_ptr<MailItem> OperationsManager::retrieveItem(const std::string& trackNum) {
    return warehouse.findAndRetrieve(trackNum);
}

Warehouse& OperationsManager::getWarehouse() { 
    return warehouse; 
}

void FleetManager::addVehicle(std::unique_ptr<Vehicle> vehicle) {
    vehicles.push_back(std::move(vehicle));
}

Vehicle* FleetManager::getSuitableVehicle(double cargoWeight, double distance) {
    if (vehicles.empty()) throw ItemNotFoundException("Fleet is empty");

    for (auto& vehicle : vehicles) {
        if (vehicle->getIsBusy()) continue;
        if (vehicle->getMaxCapacity() < cargoWeight) continue;
        if (!vehicle->canCoverDistance(distance)) continue;
        
        return vehicle.get();
    }
    
    throw ItemNotFoundException("No suitable vehicle found for this cargo/distance");
}

void FleetManager::releaseVehicle(Vehicle* vehicle) {
    if (vehicle) {
        vehicle->setBusy(false);
        vehicle->unloadAll();
    }
}

void FleetManager::serviceAllVehicles() {
    for(auto& vehicle : vehicles) {
        vehicle->performMaintenance();
        if (auto mv = dynamic_cast<MotorVehicle*>(vehicle.get())) {
            mv->refuel(1000.0);
        }
    }
}

size_t FleetManager::getFleetSize() const { 
    return vehicles.size(); 
}


SortingCenter::SortingCenter(std::string curname, int cap) : name(curname), capacityPerHour(cap) {}

void SortingCenter::processBatch(std::vector<std::unique_ptr<MailItem>>& batch) {
    for (auto& item : batch) {
        item->send();
    }
}

std::string SortingCenter::getName() const {
     return name; 
}

LogisticsManager::LogisticsManager(HRManager* hm, FleetManager* fm) 
    : hr(hm), fleet(fm) {}

std::unique_ptr<DeliveryRoute> LogisticsManager::organizeDelivery(
    std::vector<std::unique_ptr<MailItem>>& cargo, 
    std::string routeName, 
    double distance) 
{
    auto route = std::make_unique<DeliveryRoute>(routeName, Date(15,12,2025));
    route->addStop(Address("Delivery Area", "City", "Street", "1", "000"), distance);

    double totalWeight = 0;
    for (const auto& item : cargo) totalWeight += item->getWeight();

    bool postmanSent = false;

        if (totalWeight <= 10.0) {
            if (dispatchPostman(cargo, route)) {
                postmanSent = true;
            }
        }

    if (!postmanSent) {
        dispatchDriver(cargo, route, distance);
    }
    
    return route;
}

bool LogisticsManager::dispatchPostman(
    std::vector<std::unique_ptr<MailItem>>& cargo, 
    std::unique_ptr<DeliveryRoute>& route) 
{
    Employee* emp = hr->findAvailableEmployee("Postman");
    if (!emp) {
        throw DriverUnavailableException();
    }
    auto postman = dynamic_cast<Postman*>(emp);
    
    if (!postman) return false; 

    for (auto& item : cargo) route->addMailItem(std::move(item));
    cargo.clear();

    postman->assignRoute(route.get());
    postman->startRoute();

    return true;
}

void LogisticsManager::dispatchDriver(
    std::vector<std::unique_ptr<MailItem>>& cargo, 
    std::unique_ptr<DeliveryRoute>& route, double dist) 
{
    double totalWeight = 0;
    for (const auto& item : cargo) {
        if(item) totalWeight += item->getWeight();
    }

    Vehicle* vehicle = fleet->getSuitableVehicle(totalWeight, dist);
    Employee* emp = hr->findAvailableEmployee("Driver");
    if (!emp) {
        throw DriverUnavailableException();
    }
    auto driver = dynamic_cast<Driver*>(emp);

    if (!driver) throw DriverUnavailableException();

    for (auto i = cargo.begin(); i != cargo.end(); ) {

    double weight = (*i)->getWeight();
    
    if (vehicle->getCurrentLoad() + weight <= vehicle->getMaxCapacity()) {
        vehicle->loadCargo(weight);
        route->addMailItem(std::move(*i));
        i = cargo.erase(i); 
    } else {
        ++i;
    }
}

    vehicle->setBusy(true);
    route->assignVehicle(vehicle);
    route->assignCarrier(driver);
    
    driver->assignRoute(route.get());
    driver->startRoute();
    
    fleet->releaseVehicle(vehicle);
}