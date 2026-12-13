#include "leisuretrip.h"

leisuretrip::leisuretrip(const std::string& tripId,
                         const std::string& destination,
                         const std::string& departureDate,
                         double price,
                         int availableSeats,
                         int durationDays,
                         const std::string& vehicleType,
                         const std::string& guideName)
    : trip(tripId, destination, departureDate, price, availableSeats),
    durationDays(durationDays),
    vehicleType(vehicleType),
    guideName(guideName) {}

int leisuretrip::getDurationDays() const { return durationDays; }
std::string leisuretrip::getVehicleType() const { return vehicleType; }
std::string leisuretrip::getGuideName() const { return guideName; }

void leisuretrip::setGuideName(const std::string& guideName) {
    this->guideName = guideName;
}

std::string leisuretrip::displayInfo() const {
    return trip::displayInfo() +
           " | Days: " + std::to_string(durationDays) +
           " | Vehicle: " + vehicleType +
           " | Guide: " + guideName;
}

std::string leisuretrip::toCSV() const {
    return trip::toCSV() + "," +
           std::to_string(durationDays) + "," +
           vehicleType + "," + guideName;
}