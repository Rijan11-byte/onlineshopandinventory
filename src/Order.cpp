#include "Order.h"
#include "Product.h"
#include "Payment.h"
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
std::string getCurrentDate() {
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::ostringstream dateStream;
    dateStream << std::put_time(&localTime, "%Y-%m-%d");
    return dateStream.str();
}
}

Order::Order(int id, const std::vector<std::shared_ptr<Product>>& products)
    : orderId(id), orderDate(getCurrentDate()), totalAmount(0), orderStatus("Created"), orderedProducts(products) {
    calculateTotal();
}

void Order::calculateTotal() {
    totalAmount = 0;
    for (const auto& p : orderedProducts) {
        totalAmount += p->getPrice();
    }
}

void Order::createOrder() {
    std::cout << "Order #" << orderId << " has been initiated.\n";
}

bool Order::confirmOrder() {
    Payment pay(2000 + orderId, totalAmount, "Credit Card");
    if (pay.processPayment()) {
        orderStatus = "Confirmed";
        std::cout << "Order #" << orderId << " status updated to: " << orderStatus << "\n";
        pay.generateReceipt();
        return true;
    }
    orderStatus = "Payment Failed";
    std::cout << "Order #" << orderId << " status updated to: " << orderStatus << "\n";
    return false;
}

void Order::displayOrder() const {
    std::cout << "Order ID: " << orderId << " | Date: " << orderDate 
              << " | Total: $" << totalAmount << " | Status: " << orderStatus << "\n";
}
