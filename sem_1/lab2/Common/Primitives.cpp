#include "Primitives.hpp"
#include <stdexcept>

bool Date::isValid(int d, int m, int y) const {
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)) days[2] = 29;
    return d >= 1 && d <= days[m];
}
Date::Date(int d, int m, int y) : day(d), month(m), year(y) {
    if (!isValid(d, m, y)) throw InvalidDataException("Invalid date.");
}

Date::Date(int d, int m, int y, int h, int min) : day(d), month(m), year(y), hour(h), minute(min) {
    if (!isValid(d, m, y)) throw InvalidDataException("Invalid date.");
}

int Date::getDay() const { 
    return day; 
}

int Date::getMonth() const { 
    return month; 
}

int Date::getYear() const { 
    return year; 
}

int Date::getHour() const { 
    return hour; 
}

void Date::setDate(int d, int m, int y) {
    if (!isValid(d, m, y)) throw InvalidDataException("Invalid date.");
    day = d; month = m; year = y;
}

void Date::setTime(int h, int min) {
    if (h < 0 || h > 23 || min < 0 || min > 59) throw InvalidDataException("Invalid time.");
    hour = h; minute = min;
}

bool Date::isWorkingHours() const { 
    return hour >= 9 && hour < 18; 
}

std::string Date::toString() const { 
    return std::to_string(day) + "." + std::to_string(month) + "." + std::to_string(year); 
}

bool Date::operator<(const Date& other) const { 
    return std::tie(year, month, day) < std::tie(other.year, other.month, other.day); 
}

Dimensions::Dimensions(double l, double w, double h) {
    setDimensions(l, w, h);
}

double Dimensions::getLength() const { 
    return length; 
}

double Dimensions::getWidth() const { 
    return width; 
}

double Dimensions::getHeight() const { 
    return height; 
}

double Dimensions::getVolume() const { 
    return length * width * height; 
}

void Dimensions::setDimensions(double l, double w, double h) {
    if (l <= 0 || w <= 0 || h <= 0) throw InvalidDataException("Dimensions must be positive");
    length = l; width = w; height = h;
}

bool Dimensions::fitsIn(const Dimensions& o) const { 
    return length <= o.length && width <= o.width && height <= o.height; 
}

Address::Address(std::string c, std::string ci, std::string s, std::string h, std::string z)
    : country(c), city(ci), street(s), houseNumber(h), zipCode(z) {
    if (!isValid()) throw InvalidDataException("Address cannot be empty.");
}
std::string Address::getCountry() const{
    return country;
}

std::string Address::getCity() const{
    return city;
}

std::string Address::getStreet() const{
    return street;
}

std::string Address::getHouseNumber() const{
    return houseNumber;
}

std::string Address::getZipCode() const { 
    return zipCode; 
}

void Address::setCountry(const std::string& newCountry) { 
    if(newCountry.empty()) throw InvalidDataException("Country cannot be empty");
    country = newCountry; 
}

void Address::setCity(const std::string& newCity) { 
    if(newCity.empty()) throw InvalidDataException("City cannot be empty");
    city = newCity; 
}

void Address::setStreet(const std::string& newStreet) { 
    if(newStreet.empty()) throw InvalidDataException("Street cannot be empty");
    street = newStreet; 
}

void Address::setHouseNumber(const std::string& newHouseNumber) { 
    if(newHouseNumber.empty()) throw InvalidDataException("House number cannot be empty");
    houseNumber = newHouseNumber; 
}

void Address::setZipCode(const std::string& newZipCode) { 
    if(newZipCode.empty()) throw InvalidDataException("Zip code number cannot be empty");
    zipCode = newZipCode; 
}


std::string Address::toString() const { 
    return country + ", " + city + ", " + street + " " + houseNumber; 
}

bool Address::isValid() const { 
    return !country.empty() && !city.empty() && !street.empty(); 
}

bool Address::operator==(const Address& o) const { 
    return zipCode == o.zipCode && street == o.street && houseNumber == o.houseNumber; 
}