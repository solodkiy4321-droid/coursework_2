#include "MainWindow.h"
#include "AddStudentDialog.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

class NumericTableItem : public QTableWidgetItem {
public:
    explicit NumericTableItem(const QString& text) : QTableWidgetItem(text) {}
    bool operator<(const QTableWidgetItem& other) const override {
        return text().toDouble() < other.text().toDouble();
    }
};

MainWindow::MainWindow(Auth& auth, FacultySystem& fs, QWidget* parent)
    : QMainWindow(parent), auth_(auth), fs_(fs) {
    setWindowTitle(QString("Планирование факультативных дисциплин — %1 (%2)")
                   .arg(QString::fromStdString(auth_.currentUser()))
                   .arg(QString::fromStdString(auth_.currentRole())));
    resize(960, 620);

    auto* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // ==========================================
    // ВКЛАДКА 1: ВСЕ СТУДЕНТЫ
    // ==========================================
    auto* tabAll = new QWidget(this);
    auto* layoutAll = new QVBoxLayout(tabAll);

    auto* topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel("Поиск (ФИО / группа):", this));
    searchEdit_ = new QLineEdit(this);
    searchEdit_->setPlaceholderText("Введите текст для фильтрации...");
    connect(searchEdit_, &QLineEdit::textChanged, this, &MainWindow::applyStudentFilter);
    topBar->addWidget(searchEdit_);

    if (auth_.isAdmin()) {
        auto* addBtn = new QPushButton("+ Добавить", this);
        auto* editBtn = new QPushButton("Редактировать", this);
        auto* delBtn = new QPushButton("Удалить", this);
        connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddStudentClicked);
        connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditStudentClicked);
        connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteStudentClicked);
        topBar->addWidget(addBtn);
        topBar->addWidget(editBtn);
        topBar->addWidget(delBtn);
    }

    auto* exportAllBtn = new QPushButton("Экспорт в CSV", this);
    connect(exportAllBtn, &QPushButton::clicked, this, &MainWindow::onExportAllCsv);
    topBar->addWidget(exportAllBtn);
    layoutAll->addLayout(topBar);

    allStudentsTable_ = new QTableWidget(this);
    allStudentsTable_->setColumnCount(8);
    allStudentsTable_->setHorizontalHeaderLabels({
        "ФИО", "Группа", "Балл", "Математика", "Физика", "Программирование", "Английский", "Базы данных"
    });
    allStudentsTable_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    allStudentsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    allStudentsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    allStudentsTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    allStudentsTable_->setSortingEnabled(true);
    layoutAll->addWidget(allStudentsTable_);
    tabs->addTab(tabAll, "Все студенты");

    // ==========================================
    // ВКЛАДКА 2: ОТБОР ПО ДИСЦИПЛИНЕ (ТОП-15)
    // ==========================================
    auto* tabDisc = new QWidget(this);
    auto* layoutDisc = new QVBoxLayout(tabDisc);

    auto* filterLayout = new QHBoxLayout();
    filterLayout->addWidget(new QLabel("Выберите дисциплину:", this));
    discCombo_ = new QComboBox(this);
    for (int i = 0; i < FacultySystem::DISC_COUNT; ++i) {
        discCombo_->addItem(QString::fromStdString(FacultySystem::disciplineName(i)));
    }
    connect(discCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::refreshDisciplineTab);
    filterLayout->addWidget(discCombo_);
    filterLayout->addStretch();

    auto* exportDiscBtn = new QPushButton("Экспорт списка в CSV", this);
    connect(exportDiscBtn, &QPushButton::clicked, this, &MainWindow::onExportDisciplineCsv);
    filterLayout->addWidget(exportDiscBtn);
    layoutDisc->addLayout(filterLayout);

    discStatsLabel_ = new QLabel(this);
    discStatsLabel_->setStyleSheet("font-weight: bold; margin: 4px 0;");
    layoutDisc->addWidget(discStatsLabel_);

    discStudentsTable_ = new QTableWidget(this);
    discStudentsTable_->setColumnCount(4);
    discStudentsTable_->setHorizontalHeaderLabels({"№", "ФИО", "Группа", "Средний балл"});
    discStudentsTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    discStudentsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    discStudentsTable_->setSortingEnabled(true);
    layoutDisc->addWidget(discStudentsTable_);
    tabs->addTab(tabDisc, "Отбор по дисциплине (Топ-15)");

    // ==========================================
    // ВКЛАДКА 3: ПОПУЛЯРНОСТЬ И ДИАГРАММА
    // ==========================================
    auto* tabPop = new QWidget(this);
    auto* layoutPop = new QVBoxLayout(tabPop);

    popularityTable_ = new QTableWidget(this);
    popularityTable_->setColumnCount(3);
    popularityTable_->setHorizontalHeaderLabels({"№", "Дисциплина", "Количество записавшихся"});
    popularityTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    popularityTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    popularityTable_->setMaximumHeight(200);
    layoutPop->addWidget(popularityTable_);

    layoutPop->addWidget(new QLabel("Визуализация популярности (оранжевым выделены дисциплины с превышением лимита):", this));
    chartWidget_ = new PopularityChartWidget(this);
    layoutPop->addWidget(chartWidget_);
    tabs->addTab(tabPop, "Популярность дисциплин");

    // ==========================================
    // ВКЛАДКА 4: ПОЛЬЗОВАТЕЛИ (ТОЛЬКО ДЛЯ ADMIN)
    // ==========================================
    if (auth_.isAdmin()) {
        auto* tabUsers = new QWidget(this);
        auto* layoutUsers = new QVBoxLayout(tabUsers);

        auto* addUserBar = new QHBoxLayout();
        newLoginEdit_ = new QLineEdit(this);
        newLoginEdit_->setPlaceholderText("Новый логин");
        newPassEdit_ = new QLineEdit(this);
        newPassEdit_->setPlaceholderText("Пароль");
        newPassEdit_->setEchoMode(QLineEdit::Password);
        newRoleCombo_ = new QComboBox(this);
        newRoleCombo_->addItems({"user", "admin"});

        auto* createUserBtn = new QPushButton("Добавить пользователя", this);
        auto* delUserBtn = new QPushButton("Удалить выбранного", this);
        connect(createUserBtn, &QPushButton::clicked, this, &MainWindow::onAddUserClicked);
        connect(delUserBtn, &QPushButton::clicked, this, &MainWindow::onDeleteUserClicked);

        addUserBar->addWidget(newLoginEdit_);
        addUserBar->addWidget(newPassEdit_);
        addUserBar->addWidget(newRoleCombo_);
        addUserBar->addWidget(createUserBtn);
        addUserBar->addWidget(delUserBtn);
        layoutUsers->addLayout(addUserBar);

        usersTable_ = new QTableWidget(this);
        usersTable_->setColumnCount(3);
        usersTable_->setHorizontalHeaderLabels({"ID", "Логин", "Роль"});
        usersTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
        usersTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
        usersTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
        usersTable_->setSelectionMode(QAbstractItemView::SingleSelection);
        layoutUsers->addWidget(usersTable_);

        tabs->addTab(tabUsers, "Управление пользователями");
        refreshUsersTab();
    }

    refreshAllTables();
}

void MainWindow::refreshAllTables() {
    cachedStudents_ = fs_.getAllStudents();
    applyStudentFilter();
    refreshDisciplineTab();

    auto pop = fs_.getPopularity();
    popularityTable_->setRowCount(static_cast<int>(pop.size()));
    for (int r = 0; r < static_cast<int>(pop.size()); ++r) {
        popularityTable_->setItem(r, 0, new NumericTableItem(QString::number(r + 1)));
        popularityTable_->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(pop[r].name)));
        popularityTable_->setItem(r, 2, new NumericTableItem(QString::number(pop[r].count)));
    }
    chartWidget_->setData(pop);
}

void MainWindow::applyStudentFilter() {
    QString filter = searchEdit_->text().trimmed().toLower();
    allStudentsTable_->setSortingEnabled(false);
    allStudentsTable_->setRowCount(0);

    for (const auto& s : cachedStudents_) {
        QString name = QString::fromStdString(s.fullName);
        QString grp = QString::fromStdString(s.group);
        if (!filter.isEmpty() && !name.toLower().contains(filter) && !grp.toLower().contains(filter)) {
            continue;
        }

        int r = allStudentsTable_->rowCount();
        allStudentsTable_->insertRow(r);

        auto* nameItem = new QTableWidgetItem(name);
        nameItem->setData(Qt::UserRole, s.id);
        allStudentsTable_->setItem(r, 0, nameItem);
        allStudentsTable_->setItem(r, 1, new QTableWidgetItem(grp));
        allStudentsTable_->setItem(r, 2, new NumericTableItem(QString::number(s.averageScore, 'f', 2)));

        for (int c = 0; c < FacultySystem::DISC_COUNT; ++c) {
            auto* item = new QTableWidgetItem(s.choices[c] ? "+" : "-");
            item->setTextAlignment(Qt::AlignCenter);
            allStudentsTable_->setItem(r, 3 + c, item);
        }
    }
    allStudentsTable_->setSortingEnabled(true);
}

void MainWindow::refreshDisciplineTab() {
    int idx = discCombo_->currentIndex();
    int totalCount = 0;
    auto list = fs_.getDisciplineStudents(idx, totalCount);

    if (totalCount > FacultySystem::LIMIT) {
        discStatsLabel_->setText(
            QString("Всего желающих: %1. Превышен лимит (%2) — отобраны лучшие по среднему баллу:")
            .arg(totalCount).arg(FacultySystem::LIMIT));
    } else {
        discStatsLabel_->setText(QString("Всего желающих: %1").arg(totalCount));
    }

    discStudentsTable_->setSortingEnabled(false);
    discStudentsTable_->setRowCount(static_cast<int>(list.size()));
    for (int r = 0; r < static_cast<int>(list.size()); ++r) {
        discStudentsTable_->setItem(r, 0, new NumericTableItem(QString::number(r + 1)));
        discStudentsTable_->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(list[r].fullName)));
        discStudentsTable_->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(list[r].group)));
        discStudentsTable_->setItem(r, 3, new NumericTableItem(QString::number(list[r].averageScore, 'f', 2)));
    }
    discStudentsTable_->setSortingEnabled(true);
}

void MainWindow::onAddStudentClicked() {
    AddStudentDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        if (fs_.addStudent(dlg.getStudent())) {
            refreshAllTables();
            QMessageBox::information(this, "Успех", "Студент добавлен.");
        } else {
            QMessageBox::critical(this, "Ошибка БД", "Не удалось добавить студента.");
        }
    }
}

void MainWindow::onEditStudentClicked() {
    int row = allStudentsTable_->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите студента в таблице для редактирования.");
        return;
    }

    int studentId = allStudentsTable_->item(row, 0)->data(Qt::UserRole).toInt();
    for (const auto& s : cachedStudents_) {
        if (s.id == studentId) {
            AddStudentDialog dlg(this, &s);
            if (dlg.exec() == QDialog::Accepted) {
                if (fs_.updateStudent(dlg.getStudent())) {
                    refreshAllTables();
                    QMessageBox::information(this, "Успех", "Данные студента обновлены.");
                } else {
                    QMessageBox::critical(this, "Ошибка БД", "Не удалось обновить данные.");
                }
            }
            break;
        }
    }
}

void MainWindow::onDeleteStudentClicked() {
    int row = allStudentsTable_->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите студента в таблице для удаления.");
        return;
    }

    int studentId = allStudentsTable_->item(row, 0)->data(Qt::UserRole).toInt();
    QString name = allStudentsTable_->item(row, 0)->text();

    if (QMessageBox::question(this, "Подтверждение",
        QString("Удалить студента %1?").arg(name)) == QMessageBox::Yes) {
        if (fs_.deleteStudent(studentId)) {
            refreshAllTables();
        } else {
            QMessageBox::critical(this, "Ошибка БД", "Не удалось удалить студента.");
        }
    }
}

void MainWindow::exportTableToCsv(QTableWidget* table, const QString& defaultName) {
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить отчет CSV", defaultName, "CSV Files (*.csv)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }

    QTextStream out(&file);
    out.setGenerateByteOrderMark(true);

    QStringList headers;
    for (int c = 0; c < table->columnCount(); ++c) {
        headers << "\"" + table->horizontalHeaderItem(c)->text() + "\"";
    }
    out << headers.join(";") << "\n";

    for (int r = 0; r < table->rowCount(); ++r) {
        QStringList rowData;
        for (int c = 0; c < table->columnCount(); ++c) {
            auto* item = table->item(r, c);
            rowData << "\"" + (item ? item->text() : "") + "\"";
        }
        out << rowData.join(";") << "\n";
    }
    file.close();
    QMessageBox::information(this, "Экспорт завершен", "Отчет успешно сохранен в CSV.");
}

void MainWindow::onExportAllCsv() {
    exportTableToCsv(allStudentsTable_, "all_students.csv");
}

void MainWindow::onExportDisciplineCsv() {
    QString discName = discCombo_->currentText();
    exportTableToCsv(discStudentsTable_, QString("top15_%1.csv").arg(discName));
}

void MainWindow::refreshUsersTab() {
    if (!usersTable_) return;
    auto users = auth_.getAllUsers();
    usersTable_->setRowCount(static_cast<int>(users.size()));
    for (int r = 0; r < static_cast<int>(users.size()); ++r) {
        usersTable_->setItem(r, 0, new QTableWidgetItem(QString::number(users[r].id)));
        usersTable_->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(users[r].login)));
        usersTable_->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(users[r].role)));
    }
}

void MainWindow::onAddUserClicked() {
    std::string login = newLoginEdit_->text().trimmed().toStdString();
    std::string pass = newPassEdit_->text().toStdString();
    std::string role = newRoleCombo_->currentText().toStdString();

    if (login.empty() || pass.empty()) {
        QMessageBox::warning(this, "Ошибка", "Введите логин и пароль нового пользователя.");
        return;
    }

    if (auth_.addUser(login, pass, role)) {
        newLoginEdit_->clear();
        newPassEdit_->clear();
        refreshUsersTab();
        QMessageBox::information(this, "Успех", "Пользователь добавлен.");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось добавить пользователя (возможно, логин уже занят).");
    }
}

void MainWindow::onDeleteUserClicked() {
    int row = usersTable_->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите пользователя для удаления.");
        return;
    }

    int id = usersTable_->item(row, 0)->text().toInt();
    std::string login = usersTable_->item(row, 1)->text().toStdString();

    if (login == auth_.currentUser()) {
        QMessageBox::warning(this, "Ошибка", "Нельзя удалить текущую активную учетную запись.");
        return;
    }

    if (auth_.deleteUser(id)) {
        refreshUsersTab();
    } else {
        QMessageBox::critical(this, "Ошибка БД", "Не удалось удалить пользователя.");
    }
}
