#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <vector>
#include "Auth.h"
#include "FacultySystem.h"
#include "PopularityChartWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(Auth& auth, FacultySystem& fs, QWidget* parent = nullptr);

private slots:
    void refreshAllTables();
    void applyStudentFilter();
    void refreshDisciplineTab();
    void refreshUsersTab();

    void onAddStudentClicked();
    void onEditStudentClicked();
    void onDeleteStudentClicked();

    void onExportAllCsv();
    void onExportDisciplineCsv();

    void onAddUserClicked();
    void onDeleteUserClicked();

private:
    void exportTableToCsv(QTableWidget* table, const QString& defaultName);

    Auth& auth_;
    FacultySystem& fs_;
    std::vector<Student> cachedStudents_;

    QLineEdit* searchEdit_;
    QTableWidget* allStudentsTable_;

    QComboBox* discCombo_;
    QLabel* discStatsLabel_;
    QTableWidget* discStudentsTable_;

    QTableWidget* popularityTable_;
    PopularityChartWidget* chartWidget_;

    QTableWidget* usersTable_ = nullptr;
    QLineEdit* newLoginEdit_ = nullptr;
    QLineEdit* newPassEdit_ = nullptr;
    QComboBox* newRoleCombo_ = nullptr;
};
