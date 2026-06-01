#include "Cart.h"
#include "Product.h"
#include <iostream>

Cart::Cart(int id) : cartId(id) {}

void Cart::addProduct(std::shared_ptr<Product> p) {
    if (p) {
        cartProducts.push_back(p);
        std::cout << p->getProductName() << " added to your cart.\n";
    }
}

void Cart::removeProduct(int productId) {
    for (auto it = cartProducts.begin(); it != cartProducts.end(); ++it) {
        if ((*it)->getProductId() == productId) {
            cartProducts.erase(it);
            return;
        }
    }
}

double Cart::calculateTotal() const {
    double total = 0;
    for (const auto& p : cartProducts) {
        total += p->getPrice();
    }
    return total;
}

void Cart::displayCart() const {
    std::cout << "\n--- Your Shopping Cart ---\n";
    if (cartProducts.empty()) {
        std::cout << "(Cart is empty)\n";
        return;
    }
    for (const auto& p : cartProducts) {
        std::cout << "- " << p->getProductName() << ": $" << p->getPrice() << "\n";
    }
    std::cout << "Total: $" << calculateTotal() << "\n";
}

void Cart::clearCart() {
    cartProducts.clear();
}

const std::vector<std::shared_ptr<Product>>& Cart::getProducts() const {
    return cartProducts;
}
