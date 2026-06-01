#include "Supplier.h"
#include "Inventory.h"
#include "Product.h"
#include <iostream>

Supplier::Supplier(int id, std::string name, std::string contact, std::string category)
    : supplierId(id), supplierName(name), contactInfo(contact), productCategory(category) {}

void Supplier::supplyProduct(Inventory& inv, int productId, int quantity) {
    if (quantity <= 0) {
        std::cout << "[Supplier Error] Supply quantity must be greater than zero.\n";
        return;
    }

    std::shared_ptr<Product> p = inv.searchProduct(productId);
    if (p) {
        int currentStock = p->getStockQuantity();
        p->updateStock(currentStock + quantity);
        std::cout << "[Supplier: " << supplierName << "] Supplied " 
                  << quantity << " units of '" << p->getProductName() 
                  << "'. New Stock: " << p->getStockQuantity() << "\n";
    } else {
        std::cout << "[Supplier Error] Product ID " << productId 
                  << " does not exist in inventory.\n";
    }
}

void Supplier::displaySupplierInfo() const {
    std::cout << "Supplier ID: " << supplierId 
              << " | Name: " << supplierName 
              << " | Category: " << productCategory << "\n";
}

int Supplier::getSupplierId() const { return supplierId; }
std::string Supplier::getSupplierName() const { return supplierName; }
