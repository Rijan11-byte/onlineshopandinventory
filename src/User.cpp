#include "User.h"
#include <iostream>

User::User(int id, std::string uname, std::string pass) 
    : userId(id), username(uname), password(pass) {}

bool User::login(std::string uname, std::string pass) {
    if (username == uname && password == pass) {
        std::cout << "[Success] Logged in as " << username << ".\n";
        return true;
    }
    std::cout << "[Failed] Invalid credentials.\n";
    return false;
}

void User::logout() {
    std::cout << username << " logged out successfully.\n";
}