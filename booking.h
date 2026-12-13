#ifndef BOOKING_H
#define BOOKING_H

#include <string>

class booking {
private:
    std::string bookingId;
    std::string customerId;
    std::string tripId;
    int seatsCount;
    double totalPrice;
    std::string status;

public:
    booking() = default;
    booking(const std::string& bookingId,
            const std::string& customerId,
            const std::string& tripId,
            int seatsCount,
            double unitPrice,
            const std::string& status = "Confirmed");

    std::string getBookingId() const;
    std::string getCustomerId() const;
    std::string getTripId() const;
    int getSeatsCount() const;
    double getTotalPrice() const;
    std::string getStatus() const;
    void cancelBooking();
    std::string displayInfo() const;
    std::string toCSV() const;
};

#endif // BOOKING_H