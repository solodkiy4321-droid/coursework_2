#pragma once
#include <vector>
#include <string>
#include "Student.h"
#include "Discipline.h"

// Главный класс-менеджер: хранит студентов, работает с файлами,
// реализует индивидуальное задание
class FacultySystem {
public:
    static const int DISC_COUNT = 5;
    static const int LIMIT = 15; // максимальное число записавшихся

    FacultySystem();

    void loadFromFile(const std::string& filename = "students.txt");
    void saveToFile(const std::string& filename = "students.txt") const;

    void addStudent(const Student& s);
    void printAll() const;
    int  size() const { return static_cast<int>(students_.size()); }

    // Пункт 1 индивидуального задания:
    // список и общее количество желающих прослушать дисциплину x,
    // при количестве > 15 — отбор 15 с лучшим средним баллом
    void showDisciplineStudents(int x) const;

    // Пункт 2: дисциплины по убыванию популярности + число записавшихся
    void showPopularity() const;

    static std::string disciplineName(int idx);

private:
    std::vector<Student> students_;
    void generateTestData();
};
