#pragma once
#include <string>
#include <vector>

class Auth {
public:
    struct UserInfo {
        int id;
        std::string login;
        std::string role;
    };

    Auth() = default;
    bool login(const std::string& l, const std::string& p);
    std::string currentRole() const { return currentRole_; }
    std::string currentUser() const { return currentUser_; }
    bool isAdmin() const { return currentRole_ == "admin"; }

    std::vector<UserInfo> getAllUsers() const;
    bool addUser(const std::string& login, const std::string& password, const std::string& role);
    bool deleteUser(int id);

private:
    std::string currentUser_;
    std::string currentRole_;
};
