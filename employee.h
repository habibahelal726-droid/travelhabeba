#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "person.h"
#include <string>

class employee : public person {
private:
    std::string employeeId;
    std::string role;
    double salary;

public:
    employee() = default;
    employee(const std::string& name,
             const std::string& nationalId,
             const std::string& phone,
             const std::string& employeeId,
             const std::string& role,
             double salary);

    std::string getEmployeeId() const;
    std::string getRole() const;
    double getSalary() const;

    void setRole(const std::string& role);
    void setSalary(double salary);

    std::string displayInfo() const override;
    std::string toCSV() const;
};

#endif // EMPLOYEE_H