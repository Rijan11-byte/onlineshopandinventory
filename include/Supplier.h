#ifndef SUPPLIER_H
#define SUPPLIER_H

#include <memory>
#include <string>

class Inventory;
class Product;

class Supplier {
private:
    int supplierId;
    std::string supplierName;
    std::string contactInfo;
    std::string productCategory;
public:
    Supplier(int id, std::string name, std::string contact, std::string category);
    void supplyProduct(Inventory& inv, int productId, int quantity);
    void displaySupplierInfo() const;
    int getSupplierId() const;
    std::string getSupplierName() const;
};

#endif
