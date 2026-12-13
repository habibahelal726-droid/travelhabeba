#include "payment.h"
#include <iomanip>
#include <sstream>

payment::payment(const std::string& paymentId,
                 const std::string& bookingId,
                 double amount,
                 const std::string& method,
                 const std::string& paymentDate,
                 const std::string& status)
    : paymentId(paymentId),
    bookingId(bookingId),
    amount(amount),
    method(method),
    paymentDate(paymentDate),
    status(status) {}

std::string payment::getPaymentId() const { return paymentId; }
std::string payment::getBookingId() const { return bookingId; }
double payment::getAmount() const { return amount; }
std::string payment::getMethod() const { return method; }
std::string payment::getPaymentDate() const { return paymentDate; }
std::string payment::getStatus() const { return status; }

void payment::markRefunded() {
    status = "Refunded";
}

std::string payment::displayInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return "Payment ID: " + paymentId +
           " | Booking: " + bookingId +
           " | Amount: " + oss.str() +
           " | Method: " + method +
           " | Date: " + paymentDate +
           " | Status: " + status;
}

std::string payment::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return paymentId + "," + bookingId + "," + oss.str() + "," +
           method + "," + paymentDate + "," + status;
}