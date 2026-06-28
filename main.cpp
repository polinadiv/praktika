#include "authwindow.h"
#include "mainwindow.h"
#include "userwindow.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

    db.setDatabaseName("C:/Users/Lenovo/Desktop/praktika/NetControlPro.db");

    if (!db.open()) {
        QMessageBox::critical(nullptr, "Помилка підключення",
                              "Не вдалося відкрити базу даних: " + db.lastError().text());
        return -1;
    }

    AuthWindow auth;
    if (auth.exec() == QDialog::Accepted) {
        if (auth.isUserAdmin()) {
            MainWindow w(auth.getUsername());
            w.show();
            return a.exec();
        } else {
            UserWindow u;
            u.show();
            return a.exec();
        }
    }
    return 0;
}