#include "hajjumratrip.h"

hajjumratrip::hajjumratrip(const std::string& tripId,
                           const std::string& destination,
                           const std::string& departureDate,
                           double price,
                           int availableSeats,
                           const std::string& packageType,
                           const std::string& makkahHotel,
                           const std::string& madinahHotel,
                           const std::string& visaNumber)
    : trip(tripId, destination, departureDate, price, availableSeats),
    packageType(packageType),
    makkahHotel(makkahHotel),
    madinahHotel(madinahHotel),
    visaNumber(visaNumber) {}

std::string hajjumratrip::getPackageType() const { return packageType; }
std::string hajjumratrip::getMakkahHotel() const { return makkahHotel; }
std::string hajjumratrip::getMadinahHotel() const { return madinahHotel; }
std::string hajjumratrip::getVisaNumber() const { return visaNumber; }

void hajjumratrip::setVisaNumber(const std::string& visaNumber) {
    this->visaNumber = visaNumber;
}

std::string hajjumratrip::displayInfo() const {
    return trip::displayInfo() +
           " | Type: " + packageType +
           " | Makkah Hotel: " + makkahHotel +
           " | Madinah Hotel: " + madinahHotel +
           " | Visa: " + visaNumber;
}

std::string hajjumratrip::toCSV() const {
    return trip::toCSV() + "," +
           packageType + "," + makkahHotel + "," +
           madinahHotel + "," + visaNumber;
}
