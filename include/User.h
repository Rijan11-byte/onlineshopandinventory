#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string username;
    std::string password;
public:
    User(int id, std::string uname, std::string pass);
    virtual ~User() = default;
    bool login(std::string uname, std::string pass);
    void logout();
    virtual void displayRole() const = 0;
};

#endif
