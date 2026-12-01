#pragma once
#include <string>

// Класс "Дисциплина" — название + количество записавшихся
class Discipline {
public:
    std::string name;
    int count;

    Discipline() : count(0) {}
    Discipline(const std::string& n, int c = 0) : name(n), count(c) {}
};
