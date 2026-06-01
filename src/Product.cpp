#include "Product.h"
#include <iostream>

Product::Product(int id, std::string name, double p, int qty, std::string cat)
    : productId(id), productName(name), price(p), stockQuantity(qty), category(cat) {}

void Product::displayProduct() const {
    std::cout << "ID: " << productId << " | " << productName 
              << " | Category: " << category << " | Price: $" << price 
              << " | Stock: " << stockQuantity << "\n";
}

void Product::updateStock(int newQty) {
    if (newQty < 0) {
        std::cout << "Stock cannot be negative for " << productName << ".\n";
        return;
    }

    stockQuantity = newQty;
}

double Product::getPrice() const { return price; }
int Product::getStockQuantity() const { return stockQuantity; }
int Product::getProductId() const { return productId; }
std::string Product::getProductName() const { return productName; }
