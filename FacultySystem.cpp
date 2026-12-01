#include "FacultySystem.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

FacultySystem::FacultySystem() {
    loadFromFile();
}

std::string FacultySystem::disciplineName(int idx) {
    static const char* names[DISC_COUNT] = {
        "Математика", "Физика", "Программирование", "Английский язык", "Базы данных"
    };
    if (idx < 0 || idx >= DISC_COUNT) return "?";
    return names[idx];
}

void FacultySystem::generateTestData() {
    // Тестовые данные: 20 студентов, многие выбрали математику,
    // чтобы проверить правило ">15 -> top-15 by score"
    struct Row { const char* name; const char* grp; double score; bool m, f, p, e, d; };
    Row rows[] = {
        { "Иванов Иван Иванович","ПО-17",91,1,0,1,0,0 },
        { "Петров Пётр Петрович","ПО-17",88,1,1,0,0,0 },
        { "Сидоров Сидор Сидорович","ПО-17",76,1,0,0,1,0 },
        { "Кузнецов Алексей Олегович","ПО-18",95,1,0,1,0,1 },
        { "Смирнова Анна Сергеевна","ПО-18",84,1,0,1,1,0 },
        { "Волков Дмитрий Игоревич","ПО-17",67,1,0,0,0,0 },
        { "Морозова Ольга Павловна","ПО-18",92,1,1,0,0,0 },
        { "Новиков Артём Викторович","ПО-17",73,1,0,1,0,1 },
        { "Фёдорова Мария Андреевна","ПО-18",89,1,0,0,1,0 },
        { "Егоров Никита Сергеевич","ПО-17",81,1,1,0,0,1 },
        { "Павлов Илья Максимович","ПО-18",64,1,0,1,0,0 },
        { "Соколова Дарья Ивановна","ПО-17",97,1,0,1,1,1 },
        { "Лебедев Роман Олегович","ПО-18",70,1,1,1,0,0 },
        { "Козлов Максим Андреевич","ПО-17",85,1,0,0,0,1 },
        { "Титова Елена Викторовна","ПО-18",78,1,1,0,1,0 },
        { "Григорьев Павел Дмитриевич","ПО-17",60,1,0,0,0,0 },
        { "Орлова Виктория Алексеевна","ПО-18",93,1,0,1,1,0 },
        { "Захаров Сергей Николаевич","ПО-17",69,1,0,0,0,1 },
        { "Белова Анастасия Игоревна","ПО-18",87,0,1,1,1,0 },
        { "Тимофеев Андрей Петрович","ПО-17",74,0,1,0,0,1 }
    };
    for (auto& r : rows) {
        std::array<bool, 5> ch{ { r.m, r.f, r.p, r.e, r.d } };
        addStudent(Student(r.name, r.grp, r.score, ch));
    }
}

void FacultySystem::addStudent(const Student& s) {
    students_.push_back(s);
}

void FacultySystem::loadFromFile(const std::string& filename) {
    std::ifstream f(filename);
    if (!f.is_open()) {
        generateTestData();
        saveToFile(filename);
        return;
    }
    students_.clear();
    Student s;
    while (f >> std::ws && std::getline(f, s.fullName)) {
        f >> s.group >> s.averageScore;
        for (int i = 0; i < DISC_COUNT; ++i) {
            int v; f >> v; s.choices[i] = (v != 0);
        }
        students_.push_back(s);
    }
    f.close();
    if (students_.empty()) {
        generateTestData();
        saveToFile(filename);
    }
}

void FacultySystem::saveToFile(const std::string& filename) const {
    std::ofstream f(filename);
    for (const auto& s : students_) {
        f << s.fullName << '\n'
            << s.group << ' ' << s.averageScore;
        for (int i = 0; i < DISC_COUNT; ++i)
            f << ' ' << (s.choices[i] ? 1 : 0);
        f << '\n';
    }
    f.close();
}

void FacultySystem::printAll() const {
    std::cout << std::left
        << std::setw(32) << "ФИО"
        << std::setw(8) << "Группа"
        << std::setw(8) << "Балл";
    for (int i = 0; i < DISC_COUNT; ++i)
        std::cout << std::setw(4) << i + 1;
    std::cout << '\n';
    std::cout << std::string(32 + 8 + 8 + 4 * DISC_COUNT, '-') << '\n';
    for (const auto& s : students_) {
        std::cout << std::left
            << std::setw(32) << s.fullName
            << std::setw(8) << s.group
            << std::setw(8) << s.averageScore;
        for (int i = 0; i < DISC_COUNT; ++i)
            std::cout << std::setw(4) << (s.choices[i] ? 1 : 0);
        std::cout << '\n';
    }
}

void FacultySystem::showDisciplineStudents(int x) const {
    std::vector<Student> chosen;
    for (const auto& s : students_)
        if (s.choices[x]) chosen.push_back(s);

    int total = static_cast<int>(chosen.size());
    std::cout << "\nДисциплина: " << disciplineName(x) << '\n';
    std::cout << "Всего желающих: " << total << '\n';

    if (total > LIMIT) {
        std::sort(chosen.begin(), chosen.end(),
            [](const Student& a, const Student& b) {
                return a.averageScore > b.averageScore;
            });
        chosen.resize(LIMIT);
        std::cout << "Желающих больше " << LIMIT
            << ". Отобраны " << LIMIT << " студентов с наибольшим баллом:\n";
    }
    else {
        std::cout << "Список студентов:\n";
    }

    std::cout << std::left
        << std::setw(4) << "№"
        << std::setw(32) << "ФИО"
        << std::setw(8) << "Группа"
        << std::setw(8) << "Балл" << '\n';
    int i = 1;
    for (const auto& s : chosen) {
        std::cout << std::left
            << std::setw(4) << i++
            << std::setw(32) << s.fullName
            << std::setw(8) << s.group
            << std::setw(8) << s.averageScore << '\n';
    }
}

void FacultySystem::showPopularity() const {
    std::vector<Discipline> list;
    for (int i = 0; i < DISC_COUNT; ++i) {
        int c = 0;
        for (const auto& s : students_) if (s.choices[i]) ++c;
        list.emplace_back(disciplineName(i), c);
    }
    std::sort(list.begin(), list.end(),
        [](const Discipline& a, const Discipline& b) {
            return a.count > b.count;
        });
    std::cout << "\nПопулярность дисциплин (по убыванию):\n";
    std::cout << std::left << std::setw(4) << "№"
        << std::setw(28) << "Дисциплина"
        << std::setw(12) << "Записались" << '\n';
    int i = 1;
    for (const auto& d : list) {
        std::cout << std::left << std::setw(4) << i++
            << std::setw(28) << d.name
            << std::setw(12) << d.count << '\n';
    }
}