#ifndef INVENTORY_H
#define INVENTORY_H

#include <memory>
#include <vector>

// Forward Declaration to prevent header inclusion loops
class Product;

class Inventory {
private:
    std::vector<std::shared_ptr<Product>> productList;
public:
    void addProduct(std::shared_ptr<Product> p);
    void removeProduct(int productId);
    std::shared_ptr<Product> searchProduct(int productId);
    void updateInventory(int productId, int newQty);
    void displayInventory() const;
};

#endif
