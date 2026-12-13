#include "systemmanager.h"
#include <fstream>
#include <sstream>

namespace {
std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ',')) {
        parts.push_back(item);
    }
    return parts;
}
} // namespace

systemmanager::systemmanager(const std::string& customersFile,
                             const std::string& employeesFile,
                             const std::string& tripsFile,
                             const std::string& hajjUmrahFile,
                             const std::string& leisureFile,
                             const std::string& bookingsFile,
                             const std::string& paymentsFile)
    : customersFile(customersFile),
    employeesFile(employeesFile),
    tripsFile(tripsFile),
    hajjUmrahFile(hajjUmrahFile),
    leisureFile(leisureFile),
    bookingsFile(bookingsFile),
    paymentsFile(paymentsFile) {}

void systemmanager::addCustomer(const customer& c) { customers.push_back(c); }
void systemmanager::addEmployee(const employee& e) { employees.push_back(e); }
void systemmanager::addTrip(const trip& t) { trips.push_back(t); }
void systemmanager::addHajjUmrahTrip(const hajjumratrip& h) { hajjUmrahTrips.push_back(h); }
void systemmanager::addLeisureTrip(const leisuretrip& l) { leisureTrips.push_back(l); }
void systemmanager::addPayment(const payment& p) { payments.push_back(p); }

bool systemmanager::createTripBooking(const std::string& bookingId,
                                      const std::string& customerId,
                                      const std::string& tripId,
                                      int seatsCount) {
    for (trip& t : trips) {
        if (t.getTripId() == tripId) {
            if (t.bookSeat(seatsCount)) {
                bookings.emplace_back(bookingId, customerId, tripId, seatsCount, t.getPrice(), "Confirmed");
                return true;
            }
            return false;
        }
    }
    return false;
}

bool systemmanager::createHajjUmrahBooking(const std::string& bookingId,
                                           const std::string& customerId,
                                           const std::string& tripId,
                                           int seatsCount) {
    for (hajjumratrip& h : hajjUmrahTrips) {
        if (h.getTripId() == tripId) {
            if (h.bookSeat(seatsCount)) {
                bookings.emplace_back(bookingId, customerId, tripId, seatsCount, h.getPrice(), "Confirmed");
                return true;
            }
            return false;
        }
    }
    return false;
}

bool systemmanager::createLeisureBooking(const std::string& bookingId,
                                         const std::string& customerId,
                                         const std::string& tripId,
                                         int seatsCount) {
    for (leisuretrip& l : leisureTrips) {
        if (l.getTripId() == tripId) {
            if (l.bookSeat(seatsCount)) {
                bookings.emplace_back(bookingId, customerId, tripId, seatsCount, l.getPrice(), "Confirmed");
                return true;
            }
            return false;
        }
    }
    return false;
}

const std::vector<customer>& systemmanager::getCustomers() const { return customers; }
const std::vector<employee>& systemmanager::getEmployees() const { return employees; }
const std::vector<trip>& systemmanager::getTrips() const { return trips; }
const std::vector<hajjumratrip>& systemmanager::getHajjUmrahTrips() const { return hajjUmrahTrips; }
const std::vector<leisuretrip>& systemmanager::getLeisureTrips() const { return leisureTrips; }
const std::vector<booking>& systemmanager::getBookings() const { return bookings; }
const std::vector<payment>& systemmanager::getPayments() const { return payments; }

void systemmanager::saveAllToCSV() const {
    std::ofstream cFile(customersFile);
    if (cFile.is_open()) {
        for (const auto& c : customers) cFile << c.toCSV() << "\n";
    }

    std::ofstream eFile(employeesFile);
    if (eFile.is_open()) {
        for (const auto& e : employees) eFile << e.toCSV() << "\n";
    }

    std::ofstream tFile(tripsFile);
    if (tFile.is_open()) {
        for (const auto& t : trips) tFile << t.toCSV() << "\n";
    }

    std::ofstream hFile(hajjUmrahFile);
    if (hFile.is_open()) {
        for (const auto& h : hajjUmrahTrips) hFile << h.toCSV() << "\n";
    }

    std::ofstream lFile(leisureFile);
    if (lFile.is_open()) {
        for (const auto& l : leisureTrips) lFile << l.toCSV() << "\n";
    }

    std::ofstream bFile(bookingsFile);
    if (bFile.is_open()) {
        for (const auto& b : bookings) bFile << b.toCSV() << "\n";
    }

    std::ofstream pFile(paymentsFile);
    if (pFile.is_open()) {
        for (const auto& p : payments) pFile << p.toCSV() << "\n";
    }
}

void systemmanager::loadAllFromCSV() {
    customers.clear();
    employees.clear();
    trips.clear();
    hajjUmrahTrips.clear();
    leisureTrips.clear();
    bookings.clear();
    payments.clear();

    std::ifstream cFile(customersFile);
    std::string line;
    while (cFile.is_open() && std::getline(cFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 6) {
            customers.emplace_back(p[1], p[2], p[3], p[0], p[4], p[5]);
        }
    }

    std::ifstream eFile(employeesFile);
    while (eFile.is_open() && std::getline(eFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 6) {
            double sal = 0.0;
            try { sal = std::stod(p[5]); } catch (...) { sal = 0.0; }
            employees.emplace_back(p[1], p[2], p[3], p[0], p[4], sal);
        }
    }

    std::ifstream tFile(tripsFile);
    while (tFile.is_open() && std::getline(tFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 5) {
            double pr = 0.0;
            int seats = 0;
            try { pr = std::stod(p[3]); } catch (...) { pr = 0.0; }
            try { seats = std::stoi(p[4]); } catch (...) { seats = 0; }
            trips.emplace_back(p[0], p[1], p[2], pr, seats);
        }
    }

    std::ifstream hFile(hajjUmrahFile);
    while (hFile.is_open() && std::getline(hFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 9) {
            double pr = 0.0;
            int seats = 0;
            try { pr = std::stod(p[3]); } catch (...) { pr = 0.0; }
            try { seats = std::stoi(p[4]); } catch (...) { seats = 0; }
            hajjUmrahTrips.emplace_back(p[0], p[1], p[2], pr, seats, p[5], p[6], p[7], p[8]);
        }
    }

    std::ifstream lFile(leisureFile);
    while (lFile.is_open() && std::getline(lFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 8) {
            double pr = 0.0;
            int seats = 0;
            int days = 0;
            try { pr = std::stod(p[3]); } catch (...) { pr = 0.0; }
            try { seats = std::stoi(p[4]); } catch (...) { seats = 0; }
            try { days = std::stoi(p[5]); } catch (...) { days = 0; }
            leisureTrips.emplace_back(p[0], p[1], p[2], pr, seats, days, p[6], p[7]);
        }
    }

    std::ifstream bFile(bookingsFile);
    while (bFile.is_open() && std::getline(bFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 6) {
            int seats = 0;
            double total = 0.0;
            try { seats = std::stoi(p[3]); } catch (...) { seats = 0; }
            try { total = std::stod(p[4]); } catch (...) { total = 0.0; }
            double unitPrice = (seats > 0) ? (total / seats) : 0.0;
            bookings.emplace_back(p[0], p[1], p[2], seats, unitPrice, p[5]);
        }
    }

    std::ifstream pFile(paymentsFile);
    while (pFile.is_open() && std::getline(pFile, line)) {
        if (line.empty()) continue;
        auto p = splitCSVLine(line);
        if (p.size() >= 6) {
            double amt = 0.0;
            try { amt = std::stod(p[2]); } catch (...) { amt = 0.0; }
            payments.emplace_back(p[0], p[1], amt, p[3], p[4], p[5]);
        }
    }
}