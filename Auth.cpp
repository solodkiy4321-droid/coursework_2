#include "Auth.h"
#include <QSqlQuery>
#include <QVariant>

bool Auth::login(const std::string& l, const std::string& p) {
    QSqlQuery query;
    query.prepare("SELECT login, role FROM users WHERE login = :login AND password = :pass");
    query.bindValue(":login", QString::fromStdString(l));
    query.bindValue(":pass", QString::fromStdString(p));

    if (query.exec() && query.next()) {
        currentUser_ = query.value(0).toString().toStdString();
        currentRole_ = query.value(1).toString().toStdString();
        return true;
    }
    return false;
}

std::vector<Auth::UserInfo> Auth::getAllUsers() const {
    std::vector<UserInfo> list;
    QSqlQuery query("SELECT id, login, role FROM users ORDER BY id");
    while (query.next()) {
        list.push_back({
            query.value(0).toInt(),
            query.value(1).toString().toStdString(),
            query.value(2).toString().toStdString()
        });
    }
    return list;
}

bool Auth::addUser(const std::string& login, const std::string& password, const std::string& role) {
    QSqlQuery query;
    query.prepare("INSERT INTO users (login, password, role) VALUES (:l, :p, :r)");
    query.bindValue(":l", QString::fromStdString(login));
    query.bindValue(":p", QString::fromStdString(password));
    query.bindValue(":r", QString::fromStdString(role));
    return query.exec();
}

bool Auth::deleteUser(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM users WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}
