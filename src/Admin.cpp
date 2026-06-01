#include "Admin.h"
#include "Inventory.h"
#include "Product.h"
#include <iostream>

Admin::Admin(int id, std::string uname, std::string pass) : User(id, uname, pass) {}

void Admin::addProductToInventory(Inventory& inv, std::shared_ptr<Product> p) {
    inv.addProduct(p);
    std::cout << "[Admin] Added product: " << p->getProductName() << " to system inventory.\n";
}

void Admin::updateProductInInventory(Inventory& inv, int pId, int qty) {
    inv.updateInventory(pId, qty);
    std::cout << "[Admin] Updated product ID " << pId << " stock to " << qty << ".\n";
}

void Admin::deleteProductFromInventory(Inventory& inv, int pId) {
    inv.removeProduct(pId);
    std::cout << "[Admin] Removed product ID " << pId << " from inventory.\n";
}

void Admin::viewInventory(Inventory& inv) const {
    inv.displayInventory();
}

void Admin::displayRole() const {
    std::cout << username << " is using the system as an Admin.\n";
}
