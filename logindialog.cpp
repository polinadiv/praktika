#include "logindialog.h"
#include "ui_logindialog.h"
#include "registerdialog.h"
#include <QMessageBox>

// Ініціалізація статичної БД користувачів за замовчуванням
QMap<QString, QPair<QString, QString>> LoginDialog::usersDatabase = {
    {"admin_olena", {"12345", "Адміністратор"}},
    {"manager_ihor", {"11111", "Менеджер"}}
};

LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent), ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
}

LoginDialog::~LoginDialog() { delete ui; }

QString LoginDialog::getUserRole() const { return currentRole; }

void LoginDialog::on_btnSignIn_clicked() {
    QString login = ui->lineEditLogin->text().trimmed();
    QString password = ui->lineEditPassword->text();

    if (usersDatabase.contains(login) && usersDatabase[login].first == password) {
        currentRole = usersDatabase[login].second;
        accept(); // Закриває діалог з успішним результатом
    } else {
        QMessageBox::critical(this, "Помилка", "Невірний логін або password!");
    }
}

void LoginDialog::on_btnOpenRegister_clicked() {
    RegisterDialog regDialog(this);
    regDialog.exec();
}
