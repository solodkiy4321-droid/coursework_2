#pragma once
#include <string>
#include <array>

class Student {
public:
    int id = 0;
    std::string fullName;
    std::string group;
    double averageScore;
    std::array<bool, 5> choices{};

    Student() : averageScore(0.0) { choices.fill(false); }
    Student(const std::string& name, const std::string& grp, double score,
        const std::array<bool, 5>& ch, int studentId = 0)
        : id(studentId), fullName(name), group(grp), averageScore(score), choices(ch) {
    }

    int countChosen() const {
        int c = 0;
        for (bool b : choices) if (b) ++c;
        return c;
    }
};
