#include "AddStudentDialog.h"
#include "FacultySystem.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QMessageBox>

AddStudentDialog::AddStudentDialog(QWidget* parent, const Student* existing) : QDialog(parent) {
    setWindowTitle(existing ? "Редактировать студента" : "Добавить студента");
    setMinimumWidth(360);

    auto* mainLayout = new QVBoxLayout(this);
    auto* formLayout = new QFormLayout();

    nameEdit_ = new QLineEdit(this);
    groupEdit_ = new QLineEdit(this);
    scoreSpin_ = new QDoubleSpinBox(this);
    scoreSpin_->setRange(0.0, 100.0);
    scoreSpin_->setDecimals(2);
    scoreSpin_->setValue(75.0);

    formLayout->addRow("ФИО:", nameEdit_);
    formLayout->addRow("Группа:", groupEdit_);
    formLayout->addRow("Средний балл:", scoreSpin_);
    mainLayout->addLayout(formLayout);

    auto* groupBox = new QGroupBox("Выбор факультативных дисциплин", this);
    auto* boxLayout = new QVBoxLayout(groupBox);

    for (int i = 0; i < FacultySystem::DISC_COUNT; ++i) {
        discChecks_[i] = new QCheckBox(QString::fromStdString(FacultySystem::disciplineName(i)), this);
        boxLayout->addWidget(discChecks_[i]);
    }
    mainLayout->addWidget(groupBox);

    if (existing) {
        studentId_ = existing->id;
        nameEdit_->setText(QString::fromStdString(existing->fullName));
        groupEdit_->setText(QString::fromStdString(existing->group));
        scoreSpin_->setValue(existing->averageScore);
        for (int i = 0; i < FacultySystem::DISC_COUNT; ++i) {
            discChecks_[i]->setChecked(existing->choices[i]);
        }
    }

    auto* saveBtn = new QPushButton("Сохранить", this);
    connect(saveBtn, &QPushButton::clicked, this, &AddStudentDialog::onSaveClicked);
    mainLayout->addWidget(saveBtn);
}

void AddStudentDialog::onSaveClicked() {
    if (nameEdit_->text().trimmed().isEmpty() || groupEdit_->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка ввода", "Заполните ФИО и группу студента.");
        return;
    }
    accept();
}

Student AddStudentDialog::getStudent() const {
    std::array<bool, 5> choices{};
    for (int i = 0; i < FacultySystem::DISC_COUNT; ++i) {
        choices[i] = discChecks_[i]->isChecked();
    }
    return Student(
        nameEdit_->text().trimmed().toStdString(),
        groupEdit_->text().trimmed().toStdString(),
        scoreSpin_->value(),
        choices,
        studentId_
    );
}
