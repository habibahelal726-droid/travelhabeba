#ifndef HAJJUMRATRIP_H
#define HAJJUMRATRIP_H

#include "trip.h"
#include <string>

class hajjumratrip : public trip {
private:
    std::string packageType;   // Hajj or Umrah
    std::string makkahHotel;
    std::string madinahHotel;
    std::string visaNumber;

public:
    hajjumratrip() = default;
    hajjumratrip(const std::string& tripId,
                 const std::string& destination,
                 const std::string& departureDate,
                 double price,
                 int availableSeats,
                 const std::string& packageType,
                 const std::string& makkahHotel,
                 const std::string& madinahHotel,
                 const std::string& visaNumber);

    std::string getPackageType() const;
    std::string getMakkahHotel() const;
    std::string getMadinahHotel() const;
    std::string getVisaNumber() const;

    void setVisaNumber(const std::string& visaNumber);

    std::string displayInfo() const override;
    std::string toCSV() const override;
};

#endif // HAJJUMRATRIP_H