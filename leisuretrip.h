#ifndef LEISURETRIP_H
#define LEISURETRIP_H

#include "trip.h"
#include <string>

class leisuretrip : public trip {
private:
    int durationDays;        // مدة الرحلة بالأيام
    std::string vehicleType; // نوع المركبة المخصصة
    std::string guideName;   // اسم المرشد السياحي

public:
    leisuretrip() = default;
    leisuretrip(const std::string& tripId,
                const std::string& destination,
                const std::string& departureDate,
                double price,
                int availableSeats,
                int durationDays,
                const std::string& vehicleType,
                const std::string& guideName);

    int getDurationDays() const;
    std::string getVehicleType() const;
    std::string getGuideName() const;

    void setGuideName(const std::string& guideName);

    std::string displayInfo() const override;
    std::string toCSV() const override;
};

#endif // LEISURETRIP_H