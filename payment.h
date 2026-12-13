#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>

class payment {
private:
    std::string paymentId;
    std::string bookingId;
    double amount;
    std::string method;      // Cash, Card, Bank Transfer...
    std::string paymentDate;
    std::string status;      // Paid, Pending, Refunded

public:
    payment() = default;
    payment(const std::string& paymentId,
            const std::string& bookingId,
            double amount,
            const std::string& method,
            const std::string& paymentDate,
            const std::string& status = "Paid");

    std::string getPaymentId() const;
    std::string getBookingId() const;
    double getAmount() const;
    std::string getMethod() const;
    std::string getPaymentDate() const;
    std::string getStatus() const;

    void markRefunded();

    std::string displayInfo() const;
    std::string toCSV() const;
};

#endif // PAYMENT_H