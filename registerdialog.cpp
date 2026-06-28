#include "registerdialog.h"
#include "ui_registerdialog.h"
#include "logindialog.h"
#include <QMessageBox>

RegisterDialog::RegisterDialog(QWidget *parent) :
    QDialog(parent), ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);
}

RegisterDialog::~RegisterDialog() { delete ui; }

void RegisterDialog::on_btnSaveUser_clicked() {
    QString login = ui->lineEditRegLogin->text().trimmed();
    QString pass = ui->lineEditPegPass->text();
    QString role = ui->comboBoxRole->currentText();

    if (login.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Заповніть усі поля реєстрації!");
        return;
    }
    LoginDialog::usersDatabase[login] = qMakePair(pass, role);
    QMessageBox::information(this, "Успіх", "Користувача успішно зареєстровано!");
    accept();
}
