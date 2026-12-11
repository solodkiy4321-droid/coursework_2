#pragma once
#include <vector>
#include <string>
#include "Student.h"
#include "Discipline.h"

class FacultySystem {
public:
    static const int DISC_COUNT = 5;
    static const int LIMIT = 15;

    FacultySystem();

    static bool connectToDatabase(const std::string& host, int port,
                                  const std::string& dbName,
                                  const std::string& user,
                                  const std::string& password);

    bool addStudent(const Student& s);
    bool updateStudent(const Student& s);
    bool deleteStudent(int studentId);

    std::vector<Student> getAllStudents() const;
    std::vector<Student> getDisciplineStudents(int discIdx, int& totalCount) const;
    std::vector<Discipline> getPopularity() const;

    static std::string disciplineName(int idx);

private:
    void generateTestDataIfEmpty();
};
