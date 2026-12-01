#pragma once
#include <string>
#include <vector>

// Класс авторизации: логин/пароль + роль (admin / user)
class Auth {
public:
    struct User {
        std::string login;
        std::string password;
        std::string role; // "admin" или "user"
    };

    Auth();
    bool login(const std::string& l, const std::string& p);
    std::string currentRole() const { return currentRole_; }
    std::string currentUser() const { return currentUser_; }
    bool isAdmin() const { return currentRole_ == "admin"; }

private:
    std::vector<User> users_;
    std::string currentUser_;
    std::string currentRole_;
    void loadUsers();
    void saveDefaultUsers();
};