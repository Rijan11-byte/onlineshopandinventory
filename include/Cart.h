#ifndef CART_H
#define CART_H

#include <memory>
#include <vector>

class Product;

class Cart {
private:
    int cartId;
    std::vector<std::shared_ptr<Product>> cartProducts;
public:
    Cart(int id);
    void addProduct(std::shared_ptr<Product> p);
    void removeProduct(int productId);
    double calculateTotal() const;
    void displayCart() const;
    void clearCart();
    const std::vector<std::shared_ptr<Product>>& getProducts() const;
};

#endif
