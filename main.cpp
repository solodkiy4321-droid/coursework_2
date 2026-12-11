#include <QApplication>
#include <QMessageBox>
#include "Auth.h"
#include "FacultySystem.h"
#include "LoginDialog.h"
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    if (!FacultySystem::connectToDatabase("localhost", 5432, "faculty_db", "postgres", "ekBu:3f[R")) {
        QMessageBox::critical(nullptr, "Ошибка подключения",
            "Не удалось подключиться к PostgreSQL.\nПроверьте параметры подключения и наличие драйвера QPSQL.");
        return 1;
    }

    Auth auth;
    LoginDialog loginDlg(auth);
    if (loginDlg.exec() != QDialog::Accepted) {
        return 0;
    }

    FacultySystem fs;
    MainWindow mainWin(auth, fs);
    mainWin.show();

    return app.exec();
}
