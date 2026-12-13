#ifndef PERSON_H
#define PERSON_H

#include <string>

class person {
protected:
    std::string name;
    std::string nationalId;
    std::string phone;

public:
    person() = default;
    person(const std::string& name, const std::string& nationalId, const std::string& phone);
    virtual ~person() = default;

    std::string getName() const;
    std::string getNationalId() const;
    std::string getPhone() const;

    bool isValidData() const;
    virtual std::string displayInfo() const;
};

#endif // PERSON_H