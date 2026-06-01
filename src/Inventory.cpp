#include "Inventory.h"
#include "Product.h"
#include <iostream>

void Inventory::addProduct(std::shared_ptr<Product> p) {
    if (p) productList.push_back(p);
}

void Inventory::removeProduct(int productId) {
    for (auto it = productList.begin(); it != productList.end(); ++it) {
        if ((*it)->getProductId() == productId) {
            productList.erase(it);
            return;
        }
    }
}

std::shared_ptr<Product> Inventory::searchProduct(int productId) {
    for (auto p : productList) {
        if (p->getProductId() == productId) return p;
    }
    return {};
}

void Inventory::updateInventory(int productId, int newQty) {
    std::shared_ptr<Product> p = searchProduct(productId);
    if (p) p->updateStock(newQty);
}

void Inventory::displayInventory() const {
    std::cout << "\n--- Current System Inventory ---\n";
    for (const auto& p : productList) {
        p->displayProduct();
    }
}
