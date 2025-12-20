#include "DeliveryRoute.hpp"
#include "../Person/Staff.hpp"
#include "../Transport/Vehicles.hpp"
#include <iostream>

DeliveryRoute::DeliveryRoute(std::string id, Date date)
    : routeId(id), assignedCarrier(nullptr), assignedVehicle(nullptr),
      totalDistance(0), estimatedTime(0), status(RouteStatus::Planned),
      express(false), creationDate(date) {}

void DeliveryRoute::assignCarrier(Carrier* emp) { 
    assignedCarrier = emp; 
}
void DeliveryRoute::assignVehicle(Vehicle* vehicle) { 
    assignedVehicle = vehicle; 
}

void DeliveryRoute::addStop(const Address& address, double distanceFromPrev) {
    stops.push_back(address);
    totalDistance += distanceFromPrev;
}

void DeliveryRoute::addMailItem(std::unique_ptr<MailItem> item) {
    if (!item) throw InvalidDataException("Cannot add null item");
    item->send();
    item->addHistoryLog("Loaded onto Route " + routeId);
    items.push_back(std::move(item));
}

double DeliveryRoute::calculateEstimatedTime() {
    if (!assignedVehicle) return 0;
    estimatedTime = assignedVehicle->estimateTravelTime(totalDistance);
    if (express) estimatedTime *= 0.8;
    return estimatedTime;
}

void DeliveryRoute::processDelivery() {
    if (!assignedCarrier) throw DriverUnavailableException();
    if (items.empty()) throw RouteEmptyException();            
    

     try {
        assignedCarrier->executeMovement(totalDistance, assignedVehicle);
    } catch (const FuelDepletedException& ) {
        status = RouteStatus::Cancelled;
        throw; 
    }

    for (auto& item : items) {
        if (item->getStatus() == MailStatus::InTransit) {
            item->arrive(); 
        }
        item->deliver();
        item->addHistoryLog("Delivered on route " + routeId);
    }

    status = RouteStatus::Completed;
    
    assignedCarrier->completeRoute();
}

std::string DeliveryRoute::getRouteId() const { 
    return routeId; 
}

int DeliveryRoute::getItemCount() const { 
    return static_cast<int>(items.size()); 
}

double DeliveryRoute::getTotalDistance() const { 
    return totalDistance; 
}

RouteStatus DeliveryRoute::getStatus() const { 
    return status; 
}

void DeliveryRoute::enableExpress() { 
    express = true; 
}

std::vector<std::unique_ptr<MailItem>> DeliveryRoute::unloadItems() {
        std::vector<std::unique_ptr<MailItem>> unloaded;
        for (auto& item : items) {
            item->addHistoryLog("Removed from Delivery Route " + routeId);
            unloaded.push_back(std::move(item));
        }
        items.clear();
        return unloaded;
    }