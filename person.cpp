#include "person.h"

person::person(const std::string& name, const std::string& nationalId, const std::string& phone)
    : name(name), nationalId(nationalId), phone(phone) {}

std::string person::getName() const { return name; }
std::string person::getNationalId() const { return nationalId; }
std::string person::getPhone() const { return phone; }

bool person::isValidData() const {
    return !name.empty() && !nationalId.empty() && !phone.empty();
}

std::string person::displayInfo() const {
    return "Name: " + name + " | ID: " + nationalId + " | Phone: " + phone;
}