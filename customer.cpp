#include "customer.h"

customer::customer(const std::string& name,
                   const std::string& nationalId,
                   const std::string& phone,
                   const std::string& customerId,
                   const std::string& passportNumber,
                   const std::string& nationality)
    : person(name, nationalId, phone),
    customerId(customerId),
    passportNumber(passportNumber),
    nationality(nationality) {}

std::string customer::getCustomerId() const { return customerId; }
std::string customer::getPassportNumber() const { return passportNumber; }
std::string customer::getNationality() const { return nationality; }

void customer::setPassportNumber(const std::string& passportNumber) {
    this->passportNumber = passportNumber;
}

void customer::setNationality(const std::string& nationality) {
    this->nationality = nationality;
}

std::string customer::displayInfo() const {
    return person::displayInfo() +
           " | Customer ID: " + customerId +
           " | Passport: " + passportNumber +
           " | Nationality: " + nationality;
}

std::string customer::toCSV() const {
    return customerId + "," + name + "," + nationalId + "," +
           phone + "," + passportNumber + "," + nationality;
}