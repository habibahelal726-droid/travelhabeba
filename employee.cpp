#include "employee.h"
#include <iomanip>
#include <sstream>

employee::employee(const std::string& name,
                   const std::string& nationalId,
                   const std::string& phone,
                   const std::string& employeeId,
                   const std::string& role,
                   double salary)
    : person(name, nationalId, phone),
    employeeId(employeeId),
    role(role),
    salary(salary) {}

std::string employee::getEmployeeId() const { return employeeId; }
std::string employee::getRole() const { return role; }
double employee::getSalary() const { return salary; }

void employee::setRole(const std::string& role) {
    this->role = role;
}

void employee::setSalary(double salary) {
    this->salary = salary;
}

std::string employee::displayInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << salary;
    return person::displayInfo() +
           " | Employee ID: " + employeeId +
           " | Role: " + role +
           " | Salary: " + oss.str();
}

std::string employee::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << salary;
    return employeeId + "," + name + "," + nationalId + "," +
           phone + "," + role + "," + oss.str();
}