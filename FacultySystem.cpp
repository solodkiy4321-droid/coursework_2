#include "FacultySystem.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

FacultySystem::FacultySystem() {
    generateTestDataIfEmpty();
}

bool FacultySystem::connectToDatabase(const std::string& host, int port,
                                      const std::string& dbName,
                                      const std::string& user,
                                      const std::string& password) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(QString::fromStdString(host));
    db.setPort(port);
    db.setDatabaseName(QString::fromStdString(dbName));
    db.setUserName(QString::fromStdString(user));
    db.setPassword(QString::fromStdString(password));

    if (!db.open()) {
        qCritical() << "Ошибка подключения к PostgreSQL:" << db.lastError().text();
        return false;
    }
    return true;
}

std::string FacultySystem::disciplineName(int idx) {
    static const char* names[DISC_COUNT] = {
        "Математика", "Физика", "Программирование", "Английский язык", "Базы данных"
    };
    if (idx < 0 || idx >= DISC_COUNT) return "?";
    return names[idx];
}

void FacultySystem::generateTestDataIfEmpty() {
    QSqlQuery checkQuery("SELECT COUNT(*) FROM students");
    if (checkQuery.next() && checkQuery.value(0).toInt() > 0) {
        return;
    }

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

    for (const auto& r : rows) {
        std::array<bool, 5> ch{ { r.m, r.f, r.p, r.e, r.d } };
        addStudent(Student(r.name, r.grp, r.score, ch));
    }
}

bool FacultySystem::addStudent(const Student& s) {
    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();

    QSqlQuery query;
    query.prepare("INSERT INTO students (full_name, group_name, average_score) "
                  "VALUES (:name, :grp, :score) RETURNING id");
    query.bindValue(":name", QString::fromStdString(s.fullName));
    query.bindValue(":grp", QString::fromStdString(s.group));
    query.bindValue(":score", s.averageScore);

    if (!query.exec() || !query.next()) {
        db.rollback();
        return false;
    }

    int studentId = query.value(0).toInt();

    QSqlQuery enrollQuery;
    enrollQuery.prepare("INSERT INTO enrollments (student_id, discipline_id) VALUES (:sid, :did)");

    for (int i = 0; i < DISC_COUNT; ++i) {
        if (s.choices[i]) {
            enrollQuery.bindValue(":sid", studentId);
            enrollQuery.bindValue(":did", i + 1);
            if (!enrollQuery.exec()) {
                db.rollback();
                return false;
            }
        }
    }

    return db.commit();
}

bool FacultySystem::updateStudent(const Student& s) {
    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();

    QSqlQuery query;
    query.prepare("UPDATE students SET full_name = :name, group_name = :grp, average_score = :score WHERE id = :id");
    query.bindValue(":name", QString::fromStdString(s.fullName));
    query.bindValue(":grp", QString::fromStdString(s.group));
    query.bindValue(":score", s.averageScore);
    query.bindValue(":id", s.id);

    if (!query.exec()) {
        db.rollback();
        return false;
    }

    QSqlQuery delQuery;
    delQuery.prepare("DELETE FROM enrollments WHERE student_id = :id");
    delQuery.bindValue(":id", s.id);
    if (!delQuery.exec()) {
        db.rollback();
        return false;
    }

    QSqlQuery enrollQuery;
    enrollQuery.prepare("INSERT INTO enrollments (student_id, discipline_id) VALUES (:sid, :did)");
    for (int i = 0; i < DISC_COUNT; ++i) {
        if (s.choices[i]) {
            enrollQuery.bindValue(":sid", s.id);
            enrollQuery.bindValue(":did", i + 1);
            if (!enrollQuery.exec()) {
                db.rollback();
                return false;
            }
        }
    }

    return db.commit();
}

bool FacultySystem::deleteStudent(int studentId) {
    QSqlQuery query;
    query.prepare("DELETE FROM students WHERE id = :id");
    query.bindValue(":id", studentId);
    return query.exec();
}

std::vector<Student> FacultySystem::getAllStudents() const {
    std::vector<Student> result;
    QSqlQuery query("SELECT id, full_name, group_name, average_score FROM students ORDER BY id");

    while (query.next()) {
        Student s;
        s.id = query.value(0).toInt();
        s.fullName = query.value(1).toString().toStdString();
        s.group = query.value(2).toString().toStdString();
        s.averageScore = query.value(3).toDouble();

        QSqlQuery chQuery;
        chQuery.prepare("SELECT discipline_id FROM enrollments WHERE student_id = :sid");
        chQuery.bindValue(":sid", s.id);
        if (chQuery.exec()) {
            while (chQuery.next()) {
                int discId = chQuery.value(0).toInt();
                if (discId >= 1 && discId <= DISC_COUNT) {
                    s.choices[discId - 1] = true;
                }
            }
        }
        result.push_back(s);
    }
    return result;
}

std::vector<Student> FacultySystem::getDisciplineStudents(int discIdx, int& totalCount) const {
    int discId = discIdx + 1;

    QSqlQuery countQuery;
    countQuery.prepare("SELECT COUNT(*) FROM enrollments WHERE discipline_id = :did");
    countQuery.bindValue(":did", discId);
    totalCount = (countQuery.exec() && countQuery.next()) ? countQuery.value(0).toInt() : 0;

    std::vector<Student> result;
    QSqlQuery query;
    query.prepare("SELECT s.id, s.full_name, s.group_name, s.average_score "
                  "FROM students s "
                  "JOIN enrollments e ON s.id = e.student_id "
                  "WHERE e.discipline_id = :did "
                  "ORDER BY s.average_score DESC "
                  "LIMIT :lim");
    query.bindValue(":did", discId);
    query.bindValue(":lim", LIMIT);

    if (query.exec()) {
        while (query.next()) {
            Student s;
            s.id = query.value(0).toInt();
            s.fullName = query.value(1).toString().toStdString();
            s.group = query.value(2).toString().toStdString();
            s.averageScore = query.value(3).toDouble();
            result.push_back(s);
        }
    }
    return result;
}

std::vector<Discipline> FacultySystem::getPopularity() const {
    std::vector<Discipline> list;
    QSqlQuery query("SELECT d.name, COUNT(e.student_id) AS cnt "
                    "FROM disciplines d "
                    "LEFT JOIN enrollments e ON d.id = e.discipline_id "
                    "GROUP BY d.id, d.name "
                    "ORDER BY cnt DESC, d.id ASC");

    while (query.next()) {
        list.emplace_back(query.value(0).toString().toStdString(), query.value(1).toInt());
    }
    return list;
}
