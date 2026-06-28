#include "authwindow.h"
#include "ui_authwindow.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

AuthWindow::AuthWindow(QWidget *parent) :
    QDialog(parent), ui(new Ui::AuthWindow), m_isAdmin(false), m_username("")
{
    ui->setupUi(this);
    this->setWindowTitle("Авторизація - NetControl Pro");

    ui->lineEdit_username->setToolTip("Введіть логін...");
    ui->lineEdit_password->setToolTip("Введіть пароль...");

    ui->lineEdit_password->clear();
    ui->lineEdit_password->setEnabled(true);
    ui->lineEdit_password->setReadOnly(false);
    ui->lineEdit_password->setPlaceholderText("Введіть пароль...");
    ui->lineEdit_password->setEchoMode(QLineEdit::Password);
    ui->lineEdit_password->raise();

    ui->pushButton_login->raise();
    ui->pushButton_register->raise();

}

AuthWindow::~AuthWindow() {
    delete ui;
}

void AuthWindow::on_pushButton_login_clicked() {
    QString user = ui->lineEdit_username->text().trimmed();
    QString pass = ui->lineEdit_password->text();

    // Додано пропущені оператори "або" (||)
    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Валідація", "Будь ласка, заповніть усі поля!");
        return;
    }

    QSqlQuery query;
    QString queryString = QString("SELECT role FROM Users WHERE username = '%1' AND password_hash = '%2'")
                              .arg(user)
                              .arg(pass);

    // Виконуємо запит ТІЛЬКИ ОДИН РАЗ
    if (!query.exec(queryString)) {
        QMessageBox::critical(this, "Помилка БД", query.lastError().text());
        return;
    }

    // Одразу читаємо результат
    if (query.next()) {
        QString userRole = query.value(0).toString();

        BaseUser* session = nullptr;
        if (userRole == "Адміністратор") {
            session = new AdminSession(user);
        } else {
            session = new ManagerSession(user, userRole);
        }

        m_isAdmin = session->isAdminRole();
        m_username = user;
        delete session;

        accept();
    } else {
        ui->label_status->setText("Невірний логін або пароль!");
        ui->label_status->setStyleSheet("color: red;");
    }
} // <--- ЦЯ ДУЖКА ТЕПЕР НА МІСЦІ! Вона успішно закриває функцію входу

void AuthWindow::on_pushButton_register_clicked() {
    QString user = ui->lineEdit_username->text().trimmed();
    QString pass = ui->lineEdit_password->text();

    // Додано пропущені оператори "або" (||)
    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Валідація", "Введіть логін та пароль для реєстрації!");
        return;
    }

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT username FROM Users WHERE username = :user");
    checkQuery.bindValue(":user", user);

    if (checkQuery.exec() && checkQuery.next()) {
        QMessageBox::critical(this, "Помилка реєстрації", "Користувач з таким логіном вже існує!");
        return;
    }

    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO Users (username, password_hash, role) VALUES (:user, :pass, 'Менеджер')");
    insertQuery.bindValue(":user", user);
    insertQuery.bindValue(":pass", pass);

    if (insertQuery.exec()) {
        QMessageBox::information(this, "Успіх", "Реєстрація успішна! Тепер ви можете увійти як Менеджер.");
    } else {
        QMessageBox::critical(this, "Помилка реєстрації", insertQuery.lastError().text());
    }
}