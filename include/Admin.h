#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include <memory>

class Inventory;
class Product;

class Admin : public User {
public:
    Admin(int id, std::string uname, std::string pass);
    void addProductToInventory(Inventory& inv, std::shared_ptr<Product> p);
    void updateProductInInventory(Inventory& inv, int pId, int qty);
    void deleteProductFromInventory(Inventory& inv, int pId);
    void viewInventory(Inventory& inv) const;
    void displayRole() const override;
};

#endif
