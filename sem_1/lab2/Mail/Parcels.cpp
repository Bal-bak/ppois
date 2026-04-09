#include "Parcels.hpp"
#include "../Exceptions/Exceptions.hpp"

Parcel::Parcel(std::string track, Address sender, Address receiver, double currentWeight, Date date,
     Priority prior, bool pay, Dimensions dim, double value)
    : MailItem(track, sender, receiver, currentWeight, date, prior, pay), size(dim), declaredValue(value) {
    
    if (value < 0) {
        throw InvalidDataException("Declared value cannot be negative");
    }
}

double Parcel::calculateCost() const {
    double volumeFactor = size.getVolume();
    return (weight * 5.0) + volumeFactor + (declaredValue * 0.1);
}

Dimensions Parcel::getDimensions() const { 
    return size; 
}

double Parcel::getDeclaredValue() const { 
    return declaredValue; 
}

void Parcel::setDimensions(const Dimensions& dim) { 
    size = dim; 
}

void Parcel::setDeclaredValue(double val) {
    if (val < 0) throw InvalidDataException("Declared value cannot be negative");
    declaredValue = val;
}

FragileParcel::FragileParcel(std::string track, Address sender, Address receiver, 
    double currentWeight, Date date, Priority prior, bool pay, Dimensions size, double value, double maxG)
    : Parcel(track, sender, receiver, currentWeight, date, prior, pay, size, value), maxGForce(maxG) {
    
    if (maxG <= 0) throw InvalidDataException("Max G-Force must be positive");
}

double FragileParcel::calculateCost() const {
    
    return Parcel::calculateCost() * 1.5;
}

double FragileParcel::getMaxGForce() const { 
    return maxGForce; 
}

void FragileParcel::setMaxGForce(double g) {
    if (g <= 0) throw InvalidDataException("Max G-Force must be positive");
    maxGForce = g;
}