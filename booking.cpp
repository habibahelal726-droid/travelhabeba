#include "booking.h"
#include <iomanip>
#include <sstream>

booking::booking(const std::string& bookingId,
                 const std::string& customerId,
                 const std::string& tripId,
                 int seatsCount,
                 double unitPrice,
                 const std::string& status)
    : bookingId(bookingId),
    customerId(customerId),
    tripId(tripId),
    seatsCount(seatsCount),
    totalPrice(seatsCount * unitPrice),
    status(status) {}

std::string booking::getBookingId() const { return bookingId; }
std::string booking::getCustomerId() const { return customerId; }
std::string booking::getTripId() const { return tripId; }
int booking::getSeatsCount() const { return seatsCount; }
double booking::getTotalPrice() const { return totalPrice; }
std::string booking::getStatus() const { return status; }

void booking::cancelBooking() {
    status = "Cancelled";
}
std::string booking::displayInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << totalPrice;
    return "Booking ID: " + bookingId +
           " | Customer: " + customerId +
           " | Trip: " + tripId +
           " | Seats: " + std::to_string(seatsCount) +
           " | Total: " + oss.str() +
           " | Status: " + status;
}

std::string booking::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << totalPrice;
    return bookingId + "," + customerId + "," + tripId + "," +
           std::to_string(seatsCount) + "," + oss.str() + "," + status;
}