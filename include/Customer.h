#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"
#include "Cart.h"
#include "Order.h"
#include <memory>

class Inventory;
class Product;

class Customer : public User {
private:
    int customerId;
    std::string customerName;
    std::string email;
    std::string address;
    std::string phone;
    Cart myCart;
    std::vector<Order> orderHistory;
public:
    Customer(int uId, std::string uname, std::string pass, int cId, std::string name, std::string mail, std::string addr, std::string ph);
    void registerCustomer();
    void viewProducts(Inventory& inv) const;
    void addToCart(std::shared_ptr<Product> p);
    void viewCart() const;
    void placeOrder();
    void viewOrderHistory() const;
    void displayRole() const override;
};

#endif
