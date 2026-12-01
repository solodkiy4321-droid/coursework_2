#include "Auth.h"
#include <fstream>
#include <iostream>

Auth::Auth() {
    loadUsers();
}

void Auth::saveDefaultUsers() {
    std::ofstream f("users.txt");
    f << "admin admin admin\n";
    f << "user user user\n";
    f.close();
}

void Auth::loadUsers() {
    std::ifstream f("users.txt");
    if (!f.is_open()) {
        saveDefaultUsers();
        f.open("users.txt");
    }
    users_.clear();
    User u;
    while (f >> u.login >> u.password >> u.role) {
        users_.push_back(u);
    }
    f.close();
}

bool Auth::login(const std::string& l, const std::string& p) {
    for (const auto& u : users_) {
        if (u.login == l && u.password == p) {
            currentUser_ = u.login;
            currentRole_ = u.role;
            return true;
        }
    }
    return false;
}