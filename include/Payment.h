#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>

class Payment {
private:
    int paymentId;
    double amount;
    std::string paymentMethod;
    std::string paymentStatus;
public:
    Payment(int id, double amt, std::string method);
    bool processPayment();
    void generateReceipt() const;
    std::string getStatus() const;
};

#endif
