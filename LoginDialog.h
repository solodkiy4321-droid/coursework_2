#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include "Auth.h"

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(Auth& auth, QWidget* parent = nullptr);

private slots:
    void onLoginClicked();

private:
    Auth& auth_;
    QLineEdit* loginEdit_;
    QLineEdit* passEdit_;
    QLabel* statusLabel_;
    int attemptsLeft_ = 3;
};
