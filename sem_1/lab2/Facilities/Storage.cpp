#include "Storage.hpp"

Shelf::Shelf(std::string id, double maxW) : sectionId(id), maxWeight(maxW), currentWeight(0) {}

bool Shelf::hasSpace(double itemWeight) const {
    return (currentWeight + itemWeight) <= maxWeight;
}

void Shelf::putItem(std::unique_ptr<MailItem> item) {
    if (!hasSpace(item->getWeight())) {
        throw OverweightItemException("Shelf"); 
    }
    currentWeight += item->getWeight();
    items.push_back(std::move(item));
}

std::unique_ptr<MailItem> Shelf::takeItem(std::string trackNum) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getTrackingNumber() == trackNum) {
            currentWeight -= (*it)->getWeight();
            std::unique_ptr<MailItem> found = std::move(*it);
            items.erase(it);
            return found;
        }
    }
    return nullptr;
}

std::string Shelf::getSectionId() const { 
    return sectionId; 
}

double Shelf::getFreeWeight() const { 
    return maxWeight - currentWeight; 
}

Warehouse::Warehouse() : totalMaxCapacity(10000.0) {
    shelves.emplace_back("Sec-A", 100.0);
    shelves.emplace_back("Sec-B", 100.0);
    shelves.emplace_back("Sec-C", 200.0);
}

double Warehouse::getTotalMaxCapacity() const { 
    return totalMaxCapacity; 
}

void Warehouse::storeItem(std::unique_ptr<MailItem> item) {
    for (auto& shelf : shelves) {
        if (shelf.hasSpace(item->getWeight())) {
            shelf.putItem(std::move(item));
            return;
        }
    }
    
    throw StorageFullException("Warehouse");
}

bool Warehouse::canAccommodate(double weight) const {
    for (const auto& shelf : shelves) {
        if (shelf.hasSpace(weight)) return true;
    }
    return false;
}

std::unique_ptr<MailItem> Warehouse::findAndRetrieve(std::string trackNum) {
    for (auto& shelf : shelves) {
        auto item = shelf.takeItem(trackNum);
        if (item) return item;
    }
    throw ItemNotFoundException(trackNum);
}


Postomat::Postomat(int currentId, int count) : id(currentId), totalCells(count), nextCode(1000) {}

int Postomat::loadPackage(std::unique_ptr<MailItem> item) {
    if (cells.size() >= (size_t)totalCells) {
        throw StorageFullException("Postomat #" + std::to_string(id));
    }
    if (item->getWeight() > 20.0) {
        throw InvalidDataException("Item too heavy for Postomat");
    }

    int code = nextCode++;
    cells[code] = std::move(item);
    return code;
}

std::unique_ptr<MailItem> Postomat::pickUp(int code) {
    auto it = cells.find(code);
    if (it == cells.end()) {
        throw InvalidDataException("Invalid Postomat Code: " + std::to_string(code));
    }
    std::unique_ptr<MailItem> item = std::move(it->second);
    cells.erase(it);
    return item;
}

int Postomat::getFreeCellsCount() const { 
    return totalCells - static_cast<int>(cells.size()); 
}