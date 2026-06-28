#include "addpaymentdialog.h"
#include "ui_addpaymentdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QMessageBox>

AddPaymentDialog::AddPaymentDialog(const QString &username, QWidget *parent) : QDialog(parent), ui(new Ui::AddPaymentDialog), m_username(username) {
    ui->setupUi(this);

    QSqlQuery q("SELECT subscriber_id, full_name FROM Subscribers");
    while(q.next()) {
        ui->comboBox_subscribers->addItem(q.value(1).toString(), q.value(0).toInt());
    }
}

AddPaymentDialog::~AddPaymentDialog() { delete ui; }

void AddPaymentDialog::on_btnPay_clicked() {
    int subId = ui->comboBox_subscribers->currentData().toInt();
    double amt = ui->spinAmount->value();
    QString curDate = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    QSqlQuery q;
    q.prepare("INSERT INTO Payments (subscriber_id, user_id, amount, payment_date) "
              "VALUES (:sub, (SELECT user_id FROM Users WHERE username = :uname), :amt, :date)");
    q.bindValue(":sub", subId);
    q.bindValue(":uname", m_username);
    q.bindValue(":amt", amt);
    q.bindValue(":date", curDate);

    if(q.exec()) {
        accept();
    } else {
        QMessageBox::critical(this, "Помилка платежу", q.lastError().text());
    }
}

void AddPaymentDialog::on_btnCancel_clicked() {
    reject();
}
