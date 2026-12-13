#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include "booking.h"
#include "customer.h"
#include "employee.h"
#include "hajjumratrip.h"
#include "leisuretrip.h"
#include "payment.h"
#include "trip.h"
#include <string>
#include <vector>

class systemmanager {
private:
    std::vector<customer> customers;
    std::vector<employee> employees;
    std::vector<trip> trips;
    std::vector<hajjumratrip> hajjUmrahTrips;
    std::vector<leisuretrip> leisureTrips;
    std::vector<booking> bookings;
    std::vector<payment> payments;

    std::string customersFile;
    std::string employeesFile;
    std::string tripsFile;
    std::string hajjUmrahFile;
    std::string leisureFile;
    std::string bookingsFile;
    std::string paymentsFile;

public:
    systemmanager(const std::string& customersFile = "customers.csv",
                  const std::string& employeesFile = "employees.csv",
                  const std::string& tripsFile = "trips.csv",
                  const std::string& hajjUmrahFile = "hajj_umrah_trips.csv",
                  const std::string& leisureFile = "leisure_trips.csv",
                  const std::string& bookingsFile = "bookings.csv",
                  const std::string& paymentsFile = "payments.csv");

    void addCustomer(const customer& c);
    void addEmployee(const employee& e);
    void addTrip(const trip& t);
    void addHajjUmrahTrip(const hajjumratrip& h);
    void addLeisureTrip(const leisuretrip& l);
    void addPayment(const payment& p);

    bool createTripBooking(const std::string& bookingId,
                           const std::string& customerId,
                           const std::string& tripId,
                           int seatsCount);

    bool createHajjUmrahBooking(const std::string& bookingId,
                                const std::string& customerId,
                                const std::string& tripId,
                                int seatsCount);

    bool createLeisureBooking(const std::string& bookingId,
                              const std::string& customerId,
                              const std::string& tripId,
                              int seatsCount);

    const std::vector<customer>& getCustomers() const;
    const std::vector<employee>& getEmployees() const;
    const std::vector<trip>& getTrips() const;
    const std::vector<hajjumratrip>& getHajjUmrahTrips() const;
    const std::vector<leisuretrip>& getLeisureTrips() const;
    const std::vector<booking>& getBookings() const;
    const std::vector<payment>& getPayments() const;

    void saveAllToCSV() const;
    void loadAllFromCSV();
};

#endif // SYSTEMMANAGER_H