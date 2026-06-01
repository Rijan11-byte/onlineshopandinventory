#ifndef ORDER_H
#define ORDER_H

#include <memory>
#include <string>
#include <vector>

class Product;

class Order {
private:
    int orderId;
    std::string orderDate;
    double totalAmount;
    std::string orderStatus;
    std::vector<std::shared_ptr<Product>> orderedProducts;
public:
    Order(int id, const std::vector<std::shared_ptr<Product>>& products);
    void createOrder();
    void calculateTotal();
    bool confirmOrder();
    void displayOrder() const;
};

#endif
