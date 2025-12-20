#include "MailItem.hpp"
#include <iostream>

MailItem::MailItem(std::string track, Address sender, Address receiver, double weight, Date date, Priority prior, bool pay)
    : trackingNumber(track), senderAddress(sender), receiverAddress(receiver), 
      weight(weight), status(MailStatus::Created), paid(pay), 
      creationDate(date), priority(prior) {
    
    if (track.empty()) {
        
        throw InvalidTrackingNumberException("Tracking number cannot be empty");
    }
    if (weight <= 0) {
        throw InvalidDataException("Weight must be positive");
    }
    addHistoryLog("Item created");
}

void MailItem::ensureStatus(MailStatus expected) const {
    if (status != expected) {
        throw InvalidStatusTransitionException("Invalid status transition requested");
    }
}

void MailItem::setStatus(MailStatus newStatus) {
    status = newStatus;
    addHistoryLog("Status changed to " + std::to_string((int)newStatus));
}

void MailItem::send() {
    ensureStatus(MailStatus::Created);
    setStatus(MailStatus::InTransit);
}

void MailItem::arrive() {
    ensureStatus(MailStatus::InTransit);
    setStatus(MailStatus::Arrived);
}

void MailItem::deliver() {
    ensureStatus(MailStatus::Arrived); 
    setStatus(MailStatus::Delivered);
}

void MailItem::returnToSender() {
    ensureStatus(MailStatus::Arrived);
    setStatus(MailStatus::Returned);
}

void MailItem::addHistoryLog(const std::string& event) {
    historyLog.push_back(event);
}

void MailItem::printHistory() const {
    std::cout << "History for " << trackingNumber << ":\n";
    for (const auto& record : historyLog) {
        std::cout << " - " << record << "\n";
    }
}

void MailItem::markPaid() {
    paid = true;
    addHistoryLog("Payment received");
}

std::string MailItem::getTrackingNumber() const { 
    return trackingNumber; 
}

Address MailItem::getSenderAddress() const { 
    return senderAddress; 
}

Address MailItem::getReceiverAddress() const { 
    return receiverAddress; 
}

MailStatus MailItem::getStatus() const { 
    return status; 
}

double MailItem::getWeight() const { 
    return weight; 
}

bool MailItem::isPaid() const { 
    return paid; 
}

Priority MailItem::getPriority() const { 
    return priority; 
}

Date MailItem::getCreationDate() const { 
    return creationDate; 
}


void MailItem::setWeight(double weight) {
    if (weight <= 0) throw InvalidDataException("Weight must be positive");
    this->weight = weight;
}

void MailItem::setPriority(Priority priority) {
    this->priority = priority;
}

void MailItem::setSenderAddress(const Address& address) { 
    senderAddress = address; 
}

void MailItem::setReceiverAddress(const Address& address) { 
    receiverAddress = address; 
}