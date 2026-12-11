#include "LoginDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QMessageBox>

LoginDialog::LoginDialog(Auth& auth, QWidget* parent)
    : QDialog(parent), auth_(auth) {
    setWindowTitle("Авторизация");
    setFixedSize(320, 180);

    auto* mainLayout = new QVBoxLayout(this);
    auto* formLayout = new QFormLayout();

    loginEdit_ = new QLineEdit(this);
    passEdit_ = new QLineEdit(this);
    passEdit_->setEchoMode(QLineEdit::Password);

    formLayout->addRow("Логин:", loginEdit_);
    formLayout->addRow("Пароль:", passEdit_);

    statusLabel_ = new QLabel("Введите учетные данные (попыток: 3)", this);
    statusLabel_->setStyleSheet("color: gray;");

    auto* loginBtn = new QPushButton("Войти", this);
    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);

    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(statusLabel_);
    mainLayout->addWidget(loginBtn);
}

void LoginDialog::onLoginClicked() {
    std::string login = loginEdit_->text().trimmed().toStdString();
    std::string pass = passEdit_->text().toStdString();

    if (auth_.login(login, pass)) {
        accept();
        return;
    }

    attemptsLeft_--;
    if (attemptsLeft_ <= 0) {
        QMessageBox::critical(this, "Ошибка", "Попытки исчерпаны. Доступ запрещён.");
        reject();
    } else {
        statusLabel_->setStyleSheet("color: red;");
        statusLabel_->setText(QString("Неверные данные. Осталось попыток: %1").arg(attemptsLeft_));
        passEdit_->clear();
    }
}
