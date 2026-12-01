#pragma once
#include <string>
#include <array>

// Класс "Студент" — хранит ФИО, группу, средний балл и выбор 5 дисциплин
class Student {
public:
    std::string fullName;
    std::string group;
    double averageScore;
    // 0-Математика, 1-Физика, 2-Программирование, 3-Английский, 4-Базы данных
    std::array<bool, 5> choices{};

    Student() : averageScore(0.0) { choices.fill(false); }
    Student(const std::string& name, const std::string& grp, double score,
        const std::array<bool, 5>& ch)
        : fullName(name), group(grp), averageScore(score), choices(ch) {
    }

    int countChosen() const {
        int c = 0;
        for (bool b : choices) if (b) ++c;
        return c;
    }
};
