#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    int productId;
    std::string productName;
    double price;
    int stockQuantity;
    std::string category;
public:
    Product(int id, std::string name, double p, int qty, std::string cat);
    void displayProduct() const;
    void updateStock(int newQty);
    double getPrice() const;
    int getStockQuantity() const;
    int getProductId() const;
    std::string getProductName() const;
};

#endif