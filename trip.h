#ifndef TRIP_H
#define TRIP_H

#include <string>

class trip {
protected:
    std::string tripId;
    std::string destination;
    std::string departureDate;
    double price;
    int availableSeats;

public:
    trip() = default;
    trip(const std::string& tripId,
         const std::string& destination,
         const std::string& departureDate,
         double price,
         int availableSeats);
    virtual ~trip() = default;

    std::string getTripId() const;
    std::string getDestination() const;
    std::string getDepartureDate() const;
    double getPrice() const;
    int getAvailableSeats() const;

    void setPrice(double price);
    bool bookSeat(int count = 1);
    void cancelSeat(int count = 1);

    virtual std::string displayInfo() const;
    virtual std::string toCSV() const;
};

#endif // TRIP_H