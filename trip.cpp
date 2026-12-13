#include "trip.h"
#include <iomanip>
#include <sstream>

trip::trip(const std::string& tripId,
           const std::string& destination,
           const std::string& departureDate,
           double price,
           int availableSeats)
    : tripId(tripId),
    destination(destination),
    departureDate(departureDate),
    price(price),
    availableSeats(availableSeats) {}

std::string trip::getTripId() const { return tripId; }
std::string trip::getDestination() const { return destination; }
std::string trip::getDepartureDate() const { return departureDate; }
double trip::getPrice() const { return price; }
int trip::getAvailableSeats() const { return availableSeats; }

void trip::setPrice(double price) {
    if (price >= 0) {
        this->price = price;
    }
}

bool trip::bookSeat(int count) {
    if (count > 0 && availableSeats >= count) {
        availableSeats -= count;
        return true;
    }
    return false;
}

void trip::cancelSeat(int count) {
    if (count > 0) {
        availableSeats += count;
    }
}

std::string trip::displayInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << price;
    return "Trip ID: " + tripId +
           " | Destination: " + destination +
           " | Date: " + departureDate +
           " | Price: " + oss.str() +
           " | Seats: " + std::to_string(availableSeats);
}

std::string trip::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << price;
    return tripId + "," + destination + "," + departureDate + "," +
           oss.str() + "," + std::to_string(availableSeats);
}