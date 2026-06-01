#include "Payment.h"
#include <iostream>

Payment::Payment(int id, double amt, std::string method)
    : paymentId(id), amount(amt), paymentMethod(method), paymentStatus("Pending") {}

bool Payment::processPayment() {
    std::cout << "Processing " << paymentMethod << " payment of $" << amount << "...\n";
    if (amount <= 0) {
        paymentStatus = "Failed";
        std::cout << "Payment failed: amount must be greater than zero.\n";
        return false;
    }

    if (paymentMethod.empty()) {
        paymentStatus = "Failed";
        std::cout << "Payment failed: payment method is required.\n";
        return false;
    }

    paymentStatus = "Completed";
    return true;
}

void Payment::generateReceipt() const {
    std::cout << "--- RECEIPT (ID: " << paymentId << ") ---\n"
              << "Amount Paid: $" << amount << "\n"
              << "Method: " << paymentMethod << "\n"
              << "Status: " << paymentStatus << "\n";
}

std::string Payment::getStatus() const {
    return paymentStatus;
}
