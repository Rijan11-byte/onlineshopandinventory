#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include "../include/Admin.h"
#include "../include/Customer.h"
#include "../include/Inventory.h"
#include "../include/Product.h"
#include "../include/Supplier.h"

namespace {
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInput();
            return value;
        }

        std::cout << "Invalid input. Please enter a number.\n";
        clearInput();
    }
}

double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInput();
            return value;
        }

        std::cout << "Invalid input. Please enter a valid amount.\n";
        clearInput();
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void showMenu() {
    std::cout << "\n========== Online Shop and Inventory ==========\n"
              << "1. View inventory\n"
              << "2. Add product to cart\n"
              << "3. View cart\n"
              << "4. Place order\n"
              << "5. View order history\n"
              << "6. Supplier restock product\n"
              << "7. Admin add new product\n"
              << "8. Admin update product stock\n"
              << "9. Admin delete product\n"
              << "0. Exit\n"
              << "Choose an option: ";
}
}

int main() {
    Inventory centralInventory;
    Admin systemAdmin(1, "admin_rijan", "securePass123");
    Supplier bookSupplier(301, "DEU Publishing Co.", "distributor@deu.ac.kr", "Books");
    Customer buyer(2, "rijan_buyer", "password123", 401, "Rijan Adhikari",
                   "rijan@deu.ac.kr", "Busan", "+82-10-0000-0000");

    systemAdmin.addProductToInventory(
        centralInventory,
        std::make_shared<Product>(101, "Lenovo Legion", 1200.00, 10, "Electronics"));
    systemAdmin.addProductToInventory(
        centralInventory,
        std::make_shared<Product>(103, "OOP II C++ Manual", 45.00, 0, "Books"));

    std::cout << "Welcome to the Online Shop and Inventory System.\n";
    systemAdmin.displayRole();
    buyer.displayRole();

    if (!buyer.login("rijan_buyer", "password123")) {
        return 1;
    }

    bool running = true;
    while (running) {
        showMenu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a menu number.\n";
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
        case 1:
            systemAdmin.viewInventory(centralInventory);
            break;

        case 2: {
            int productId = readInt("Enter product ID to add to cart: ");
            buyer.addToCart(centralInventory.searchProduct(productId));
            break;
        }

        case 3:
            buyer.viewCart();
            break;

        case 4:
            buyer.placeOrder();
            break;

        case 5:
            buyer.viewOrderHistory();
            break;

        case 6: {
            bookSupplier.displaySupplierInfo();
            int productId = readInt("Enter product ID to restock: ");
            int quantity = readInt("Enter quantity to supply: ");
            bookSupplier.supplyProduct(centralInventory, productId, quantity);
            break;
        }

        case 7: {
            int productId = readInt("Enter new product ID: ");
            std::string name = readLine("Enter product name: ");
            double price = readDouble("Enter price: ");
            int quantity = readInt("Enter stock quantity: ");
            std::string category = readLine("Enter category: ");

            systemAdmin.addProductToInventory(
                centralInventory,
                std::make_shared<Product>(productId, name, price, quantity, category));
            break;
        }

        case 8: {
            int productId = readInt("Enter product ID to update: ");
            int quantity = readInt("Enter new stock quantity: ");
            systemAdmin.updateProductInInventory(centralInventory, productId, quantity);
            break;
        }

        case 9: {
            int productId = readInt("Enter product ID to delete: ");
            systemAdmin.deleteProductFromInventory(centralInventory, productId);
            break;
        }

        case 0:
            running = false;
            break;

        default:
            std::cout << "Invalid option. Please choose from the menu.\n";
            break;
        }
    }

    buyer.logout();
    std::cout << "Thank you for using the system.\n";
    return 0;
}
