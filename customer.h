#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "person.h"
#include <string>

class customer : public person {
private:
    std::string customerId;
    std::string passportNumber;
    std::string nationality;

public:
    customer() = default;
    customer(const std::string& name,
             const std::string& nationalId,
             const std::string& phone,
             const std::string& customerId,
             const std::string& passportNumber,
             const std::string& nationality);

    std::string getCustomerId() const;
    std::string getPassportNumber() const;
    std::string getNationality() const;

    void setPassportNumber(const std::string& passportNumber);
    void setNationality(const std::string& nationality);

    std::string displayInfo() const override;
    std::string toCSV() const;
};

#endif // CUSTOMER_H