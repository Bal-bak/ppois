#include "Letters.hpp"

Letter::Letter(std::string track, Address sender, Address receiver, double weight, Date date, Priority prior, bool pay, LetterFormat format)
    : MailItem(track, sender, receiver, weight, date, prior, pay), letterFormat(format) {}

double Letter::calculateCost() const {
    return weight * 50.0;
}

LetterFormat Letter::getFormat() const { 
    return letterFormat; 
}

void Letter::setFormat(LetterFormat format) { 
    letterFormat = format; 
}


RegisteredLetter::RegisteredLetter(std::string track, Address sender, Address receiver, 
    double weight, Date date, Priority prior, bool pay, LetterFormat format, DeliveryMethod type)
    : Letter(track, sender, receiver, weight, date, prior, pay, format), typeOfDelivery(type) {}

double RegisteredLetter::calculateCost() const {
    return Letter::calculateCost() * 2.0; 
}

DeliveryMethod RegisteredLetter::getDeliveryMethod() const { 
    return typeOfDelivery; 
}

void RegisteredLetter::setDeliveryMethod(DeliveryMethod type) { 
    typeOfDelivery = type; 
}

Postcard::Postcard(std::string track, Address sender, Address receiver, Date date, Priority prior, bool pay, std::string img)
    : MailItem(track, sender, receiver, 0.01, date, prior, pay), imageUrl(img) {
    if (img.empty()) throw InvalidDataException("Image URL cannot be empty");
}

double Postcard::calculateCost() const {
    return 5.0; 
}

std::string Postcard::getImageUrl() const { return imageUrl; }