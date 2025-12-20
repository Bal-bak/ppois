#include "PostOffice.hpp"

PostOffice::PostOffice(std::string nameOfPostOffice, Address addressOfPostOffice,  std::string phone)
    : name(nameOfPostOffice), address(addressOfPostOffice), isOpen(false),
      finance(10000.0), contactPhone(phone),
      hr(), operations(), fleet(), logistics(&hr, &fleet),
      complaintCount(0), officeRating(5.0) {
    
    if (name.empty()) throw InvalidDataException("Post Office name cannot be empty");
}

void PostOffice::openOffice(const Manager& manager) {
    isOpen = true;
    finance.getCashRegister().openShift();
    std::cout << "Post Office " << name << " is now OPEN.\n";
}

std::string PostOffice::getContactPhone() const { 
    return contactPhone; 
}

void PostOffice::closeOffice() {
    isOpen = false;
    try {
        finance.getCashRegister().closeShift();
        finance.payUtilityBills();
    } catch (const PostOfficeException& e) {
        std::cerr << "Closing warning: " << e.what() << "\n";
    }
    std::cout << "Post Office " << name << " is now CLOSED.\n";
}

void PostOffice::approveExpenses(Manager& boss) {
    try {
        boss.approveExpense(500.0); 
        finance.payUtilityBills();
    } catch (const NegativePaymentException& e) {
        std::cerr << "Manager Error: " << e.what() << "\n";
    } catch (const InsufficientFundsException& e) {
        std::cerr << "Critical Finance Error: " << e.what() << "\n";
    }
}


void PostOffice::hireEmployee(const Manager& boss, std::unique_ptr<Employee> emp) {
    hr.hireEmployee(std::move(emp));
}

void PostOffice::fireEmployee(const Manager& boss, int employeeId) {
    try {
        hr.fireEmployee(employeeId);
    } catch (const ItemNotFoundException& e) {
        std::cerr << "HR Error: " << e.what() << "\n";
    }
}


void PostOffice::buyVehicle(std::unique_ptr<Vehicle> vehicle) {
    if (!vehicle) throw InvalidDataException("Cannot buy null vehicle");
    fleet.addVehicle(std::move(vehicle));
}


void PostOffice::processOutgoingMail(Cashier& cashier, Customer& client, std::unique_ptr<MailItem> item) {
    if (!isOpen) {
        std::cout << "We are closed!\n";
        return;
    }

    try {
        if (!cashier.isShiftOpen()) {
            throw ShiftClosedException(); 
        }

        double cost = operations.prepareItemForDispatch(*item);

        finance.processPayment(client, cost, cashier.getName());

        item->markPaid();
        item->send(); 
        client.addLoyaltyPoints((int)cost / 10);

        operations.storeItem(std::move(item));

        std::cout << "Success! Item accepted. Cost: " << cost << "\n";

    } catch (const PostOfficeException& e) {
        std::cerr << "Transaction Failed: " << e.what() << "\n";
    }
}

void PostOffice::handOutParcel(Customer& client, std::string trackNum) {
    if (!isOpen) return;

    try {
        std::unique_ptr<MailItem> item = operations.retrieveItem(trackNum);

        if (!(client.getAddress() == item->getReceiverAddress())) {
            operations.storeItem(std::move(item));
            throw InvalidDataException("Wrong recipient address!");
        }

        client.receivePackage(trackNum);
        item->deliver(); 
        item->addHistoryLog("Handed out at " + name);
        
        std::cout << "Parcel " << trackNum << " handed to " << client.getName() << "\n";

    } catch (const PostOfficeException& e) {
        std::cerr << "Issue handing out parcel: " << e.what() << "\n";
    }
}

std::vector<std::unique_ptr<MailItem>> PostOffice::collectCargo(const std::vector<std::string>& tracks) {
    std::vector<std::unique_ptr<MailItem>> cargo;
    for (const auto& track : tracks) {
        try {
            cargo.push_back(operations.retrieveItem(track));
        } catch (const ItemNotFoundException&) {
            std::cerr << "Warning: Item " << track << " not found in warehouse, skipping.\n";
        }
    }
    return cargo;
}


void PostOffice::startDeliveryRoute(const std::vector<std::string>& trackNumbers, std::string routeName, double distanceKm) {
    auto cargo = collectCargo(trackNumbers);
    
    if (cargo.empty()) {
        throw RouteEmptyException(); 
    }

    try {
        auto route = logistics.organizeDelivery(cargo, routeName, distanceKm);
        
        activeRoutes.push_back(std::move(route));

    } catch (const PostOfficeException& e) {
        std::cerr << "Delivery Failed: " << e.what() << "\n";  
        for (auto& item : cargo) {
            if (item) operations.storeItem(std::move(item));
        }
    }
}

std::string PostOffice::getName() const { 
    return name; 
}

Address PostOffice::getAddress() const { 
    return address; 
}

bool PostOffice::isOfficeOpen() const { 
    return isOpen; 
}

double PostOffice::getRating() const { 
    return officeRating; 
}

const FinanceManager& PostOffice::getFinance() const { 
    return finance; 
}

const HRManager& PostOffice::getHR() const { 
    return hr; 
}