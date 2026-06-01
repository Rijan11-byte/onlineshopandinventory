#include "Customer.h"
#include "Inventory.h"
#include "Product.h"
#include <iostream>
#include <map>

Customer::Customer(int uId, std::string uname, std::string pass, int cId, std::string name, std::string mail, std::string addr, std::string ph)
    : User(uId, uname, pass), customerId(cId), customerName(name), email(mail), address(addr), phone(ph), myCart(cId * 10) {}

void Customer::registerCustomer() {
    std::cout << "Customer Account registered for " << customerName << " (" << email << ").\n";
}

void Customer::viewProducts(Inventory& inv) const {
    inv.displayInventory();
}

void Customer::addToCart(std::shared_ptr<Product> p) {
    if (p && p->getStockQuantity() > 0) {
        int alreadyInCart = 0;
        for (const auto& cartProduct : myCart.getProducts()) {
            if (cartProduct->getProductId() == p->getProductId()) {
                alreadyInCart++;
            }
        }

        if (alreadyInCart >= p->getStockQuantity()) {
            std::cout << "Sorry, only " << p->getStockQuantity()
                      << " units of " << p->getProductName() << " are available.\n";
            return;
        }

        myCart.addProduct(p);
    } else if (p) {
        std::cout << "Sorry, " << p->getProductName() << " is currently out of stock.\n";
    } else {
        std::cout << "Product not found.\n";
    }
}

void Customer::viewCart() const {
    myCart.displayCart();
}

void Customer::placeOrder() {
    if (myCart.getProducts().empty()) {
        std::cout << "Cannot place an order with an empty cart.\n";
        return;
    }

    std::map<int, int> requestedQuantities;
    std::map<int, std::shared_ptr<Product>> productsById;
    for (const auto& p : myCart.getProducts()) {
        requestedQuantities[p->getProductId()]++;
        productsById[p->getProductId()] = p;
    }

    for (const auto& item : requestedQuantities) {
        const auto& p = productsById[item.first];
        if (item.second > p->getStockQuantity()) {
            std::cout << "Order cannot be completed. Requested " << item.second
                      << " units of " << p->getProductName() << ", but only "
                      << p->getStockQuantity() << " are available.\n";
            return;
        }
    }

    int newOrderId = 7000 + orderHistory.size() + 1;
    Order newOrder(newOrderId, myCart.getProducts());
    newOrder.createOrder();
    if (!newOrder.confirmOrder()) {
        std::cout << "Order could not be completed because payment failed.\n";
        return;
    }
    
    for (const auto& item : requestedQuantities) {
        const auto& p = productsById[item.first];
        p->updateStock(p->getStockQuantity() - item.second);
    }
    
    orderHistory.push_back(newOrder);
    myCart.clearCart();
}

void Customer::viewOrderHistory() const {
    std::cout << "\n--- Order History for " << customerName << " ---\n";
    if (orderHistory.empty()) {
        std::cout << "No previous orders.\n";
        return;
    }
    for (const auto& o : orderHistory) {
        o.displayOrder();
    }
}

void Customer::displayRole() const {
    std::cout << username << " is using the system as a Customer.\n";
}
