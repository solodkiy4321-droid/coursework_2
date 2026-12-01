#include <iostream>
#include <limits>
#include "Auth.h"
#include "FacultySystem.h"
#include <windows.h>

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt, int lo, int hi) {
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= lo && v <= hi) {
            clearInput();
            return v;
        }
        std::cout << "Ошибка ввода. Введите число от " << lo << " до " << hi << ".\n";
        clearInput();
    }
}

// Меню администратора: добавление студента
static void adminMenu(FacultySystem& fs) {
    int choice;
    do {
        std::cout << "\n=== Меню администратора ===\n"
            << "1. Показать всех студентов\n"
            << "2. Добавить студента\n"
            << "3. Сохранить в файл\n"
            << "0. Назад\n";
        choice = readInt("Выбор: ", 0, 3);
        switch (choice) {
        case 1: fs.printAll(); break;
        case 2: {
            Student s;
            std::cout << "ФИО: "; std::getline(std::cin, s.fullName);
            std::cout << "Группа: "; std::getline(std::cin, s.group);
            std::cout << "Средний балл: ";
            while (!(std::cin >> s.averageScore)) {
                std::cout << "Ошибка. Введите число: "; clearInput();
            }
            clearInput();
            std::cout << "Выбор дисциплин (1/0):\n";
            for (int i = 0; i < FacultySystem::DISC_COUNT; ++i) {
                s.choices[i] = readInt("  " + FacultySystem::disciplineName(i) + ": ", 0, 1) == 1;
            }
            fs.addStudent(s);
            fs.saveToFile();
            std::cout << "Студент добавлен.\n";
            break;
        }
        case 3: fs.saveToFile(); std::cout << "Сохранено.\n"; break;
        }
    } while (choice != 0);
}

// Меню пользователя: пункты индивидуального задания
static void userMenu(FacultySystem& fs) {
    int choice;
    do {
        std::cout << "\n=== Меню пользователя ===\n"
            << "1. Список желающих по дисциплине (с лимитом 15)\n"
            << "2. Популярность дисциплин\n"
            << "3. Показать всех студентов\n"
            << "0. Назад\n";
        choice = readInt("Выбор: ", 0, 3);
        switch (choice) {
        case 1: {
            std::cout << "Дисциплины:\n";
            for (int i = 0; i < FacultySystem::DISC_COUNT; ++i)
                std::cout << "  " << i + 1 << ". " << FacultySystem::disciplineName(i) << '\n';
            int x = readInt("Номер дисциплины: ", 1, FacultySystem::DISC_COUNT);
            fs.showDisciplineStudents(x - 1);
            break;
        }
        case 2: fs.showPopularity(); break;
        case 3: fs.printAll(); break;
        }
    } while (choice != 0);
}

int main() {
    SetConsoleCP(1251);       // Кодировка ввода консоли
    SetConsoleOutputCP(1251); // Кодировка вывода консоли
    setlocale(LC_ALL, "Russian");
    std::cout << "Курсовой проект: планирование факультативных дисциплин\n";

    Auth auth;
    std::string login, pass;
    bool ok = false;
    for (int attempt = 0; attempt < 3 && !ok; ++attempt) {
        std::cout << "Логин: ";  std::getline(std::cin, login);
        std::cout << "Пароль: "; std::getline(std::cin, pass);
        ok = auth.login(login, pass);
        if (!ok) std::cout << "Неверные данные. Попыток осталось: " << 2 - attempt << '\n';
    }
    if (!ok) { std::cout << "Доступ запрещён.\n"; return 1; }

    std::cout << "Добро пожаловать, " << auth.currentUser()
        << " (роль: " << auth.currentRole() << ")\n";

    FacultySystem fs;

    int choice;
    do {
        std::cout << "\n=== Главное меню ===\n"
            << "1. Меню пользователя\n"
            << "2. Меню администратора" << (auth.isAdmin() ? "" : " (недоступно)") << '\n'
            << "0. Выход\n";
        choice = readInt("Выбор: ", 0, 2);
        switch (choice) {
        case 1: userMenu(fs); break;
        case 2:
            if (auth.isAdmin()) adminMenu(fs);
            else std::cout << "Недостаточно прав.\n";
            break;
        }
    } while (choice != 0);

    fs.saveToFile();
    std::cout << "Данные сохранены. До свидания.\n";
    return 0;
}