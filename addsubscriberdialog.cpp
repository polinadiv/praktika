#include "addsubscriberdialog.h"
#include "ui_addsubscriberdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

AddSubscriberDialog::AddSubscriberDialog(QWidget *parent) : QDialog(parent), ui(new Ui::AddSubscriberDialog) {
    ui->setupUi(this);
    loadTariffs();
}

AddSubscriberDialog::~AddSubscriberDialog() { delete ui; }

void AddSubscriberDialog::loadTariffs() {
    QSqlQuery q;
    if (!q.exec("SELECT tariff_id, name FROM Tariffs ORDER BY name")) {
        QMessageBox::warning(this, "Тарифи", "Помилка завантаження тарифів: " + q.lastError().text());
        return;
    }
    while(q.next()) {
        ui->comboBox_tariffs->addItem(q.value(1).toString(), q.value(0).toInt());
    }
    if (ui->comboBox_tariffs->count() == 0)
        QMessageBox::warning(this, "Тарифи", "Список тарифів порожній. Спочатку додайте тарифи.");
}

void AddSubscriberDialog::on_btnSave_clicked() {
    QString name = ui->lineEdit_name->text().trimmed();
    if(name.isEmpty()) {
        QMessageBox::warning(this, "Валідація", "ПІБ обов'язкове!");
        return;
    }

    int tariffId = ui->comboBox_tariffs->currentData().toInt();

    QSqlQuery q;
    q.prepare("INSERT INTO Subscribers (full_name, phone, address, tariff_id, contract_date) VALUES (:name, :phone, :addr, :tId, date('now'))");
    q.bindValue(":name", name);
    q.bindValue(":phone", ui->lineEdit_phone->text());
    q.bindValue(":addr", ui->lineEdit_address->text());
    q.bindValue(":tId", tariffId);

    if(q.exec()) {
        accept();
    } else {
        QMessageBox::critical(this, "Помилка збереження", q.lastError().text());
    }
}

void AddSubscriberDialog::on_btnCancel_clicked() {
    reject();
}
