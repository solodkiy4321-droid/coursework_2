#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <array>
#include "Student.h"

class AddStudentDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddStudentDialog(QWidget* parent = nullptr, const Student* existing = nullptr);
    Student getStudent() const;

private slots:
    void onSaveClicked();

private:
    int studentId_ = 0;
    QLineEdit* nameEdit_;
    QLineEdit* groupEdit_;
    QDoubleSpinBox* scoreSpin_;
    std::array<QCheckBox*, 5> discChecks_;
};
