#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aboutdialog.h"
#include "addsubscriberdialog.h"
#include "addpaymentdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

MainWindow::MainWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_username(username)
{
    ui->setupUi(this);
    this->setWindowTitle("NetControl Pro - Адміністратор");

    // Subscribers table
    ui->tableSubscribers->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableSubscribers->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableSubscribers->horizontalHeader()->setStretchLastSection(true);

    // Tariffs table
    ui->tableTariffs->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableTariffs->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableTariffs->horizontalHeader()->setStretchLastSection(true);

    // Payments table
    ui->tablePayments->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tablePayments->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tablePayments->horizontalHeader()->setStretchLastSection(true);

    loadSubscribers();
    loadTariffTable();
    populateUserFilter();
    loadPayments();
    loadUsers();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ── Subscribers ─────────────────────────────────────────────────────────────

void MainWindow::loadSubscribers()
{
    ui->tableSubscribers->setRowCount(0);
    QSqlQuery q;
    if (!q.exec(
        "SELECT s.subscriber_id, s.full_name, COALESCE(t.name,'—'), "
        "       s.phone, s.contract_date, COALESCE(SUM(p.amount),0), "
        "       ROUND(COALESCE(SUM(p.amount),0) - COALESCE(t.price_uah,0), 2) "
        "FROM Subscribers s "
        "LEFT JOIN Tariffs t ON s.tariff_id = t.tariff_id "
        "LEFT JOIN Payments p ON s.subscriber_id = p.subscriber_id "
        "GROUP BY s.subscriber_id "
        "ORDER BY s.full_name")) {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
        return;
    }
    int row = 0;
    while (q.next()) {
        ui->tableSubscribers->insertRow(row);
        for (int i = 0; i < 7; ++i)
            ui->tableSubscribers->setItem(row, i, new QTableWidgetItem(q.value(i).toString()));
        row++;
    }
}

void MainWindow::on_pushButton_clicked()
{
    AddSubscriberDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        loadSubscribers();
        loadPayments();
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    int row = ui->tableSubscribers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Видалення", "Виберіть рядок для видалення!");
        return;
    }
    int id = ui->tableSubscribers->item(row, 0)->text().toInt();
    QString name = ui->tableSubscribers->item(row, 1)->text();
    if (QMessageBox::question(this, "Підтвердження",
            QString("Видалити абонента «%1»?").arg(name)) != QMessageBox::Yes)
        return;
    QSqlQuery q;
    q.prepare("DELETE FROM Subscribers WHERE subscriber_id = :id");
    q.bindValue(":id", id);
    if (q.exec()) {
        loadSubscribers();
        loadPayments();
    } else {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
    }
}

void MainWindow::on_lineEdit_searchSub_textChanged(const QString &text)
{
    for (int i = 0; i < ui->tableSubscribers->rowCount(); ++i) {
        bool match = ui->tableSubscribers->item(i, 1)->text()
                         .contains(text, Qt::CaseInsensitive);
        ui->tableSubscribers->setRowHidden(i, !match);
    }
}

// ── Tariffs ──────────────────────────────────────────────────────────────────

void MainWindow::loadTariffTable()
{
    ui->tableTariffs->setRowCount(0);
    QSqlQuery q;
    if (!q.exec("SELECT tariff_id, name, speed_mbps, price_uah FROM Tariffs ORDER BY tariff_id")) {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
        return;
    }
    int row = 0;
    while (q.next()) {
        ui->tableTariffs->insertRow(row);
        for (int i = 0; i < 4; ++i)
            ui->tableTariffs->setItem(row, i, new QTableWidgetItem(q.value(i).toString()));
        row++;
    }
}

void MainWindow::on_pushButton_addTariff_clicked()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Новий тариф", "Назва тарифу:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    int speed = QInputDialog::getInt(this, "Новий тариф", "Швидкість (Мбіт/с):", 100, 1, 10000, 1, &ok);
    if (!ok) return;

    double price = QInputDialog::getDouble(this, "Новий тариф", "Ціна (грн/міс):", 200.0, 0.01, 99999.99, 2, &ok);
    if (!ok) return;

    QSqlQuery q;
    q.prepare("INSERT INTO Tariffs (name, speed_mbps, price_uah) VALUES (:name, :speed, :price)");
    q.bindValue(":name", name.trimmed());
    q.bindValue(":speed", speed);
    q.bindValue(":price", price);
    if (q.exec()) {
        loadTariffTable();
    } else {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
    }
}

void MainWindow::on_pushButton_delTariff_clicked()
{
    int row = ui->tableTariffs->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Видалення", "Виберіть тариф для видалення!");
        return;
    }
    int id = ui->tableTariffs->item(row, 0)->text().toInt();
    QString name = ui->tableTariffs->item(row, 1)->text();
    if (QMessageBox::question(this, "Підтвердження",
            QString("Видалити тариф «%1»?\nАбонентам буде знято тариф.").arg(name)) != QMessageBox::Yes)
        return;
    QSqlQuery q;
    q.prepare("DELETE FROM Tariffs WHERE tariff_id = :id");
    q.bindValue(":id", id);
    if (q.exec()) {
        loadTariffTable();
        loadSubscribers();
    } else {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
    }
}

// ── Payments ─────────────────────────────────────────────────────────────────

void MainWindow::populateUserFilter()
{
    ui->comboBox_filterUser->blockSignals(true);
    ui->comboBox_filterUser->clear();
    ui->comboBox_filterUser->addItem("Усі користувачі", QVariant());
    QSqlQuery q("SELECT user_id, username FROM Users ORDER BY username");
    while (q.next())
        ui->comboBox_filterUser->addItem(q.value(1).toString(), q.value(0).toInt());
    ui->comboBox_filterUser->blockSignals(false);
}

void MainWindow::loadPayments()
{
    ui->tablePayments->setRowCount(0);
    QSqlQuery q;
    QString sql =
        "SELECT p.payment_id, COALESCE(s.full_name,'—'), p.amount, p.payment_date, COALESCE(u.username,'—') "
        "FROM Payments p "
        "LEFT JOIN Subscribers s ON p.subscriber_id = s.subscriber_id "
        "LEFT JOIN Users u ON p.user_id = u.user_id ";
    int userId = ui->comboBox_filterUser->currentData().toInt();
    bool filtered = ui->comboBox_filterUser->currentData().isValid();
    if (filtered)
        sql += QString("WHERE p.user_id = %1 ").arg(userId);
    sql += "ORDER BY p.payment_date DESC";
    if (!q.exec(sql)) {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
        return;
    }
    int row = 0;
    while (q.next()) {
        ui->tablePayments->insertRow(row);
        for (int i = 0; i < 5; ++i)
            ui->tablePayments->setItem(row, i, new QTableWidgetItem(q.value(i).toString()));
        row++;
    }
}

void MainWindow::on_comboBox_filterUser_currentIndexChanged(int /*index*/)
{
    loadPayments();
}

void MainWindow::on_pushButton_addPayment_clicked()
{
    AddPaymentDialog dlg(m_username, this);
    if (dlg.exec() == QDialog::Accepted) {
        loadPayments();
        loadSubscribers();
    }
}

// ── Menu ─────────────────────────────────────────────────────────────────────

void MainWindow::on_action_4_triggered()
{
    AboutDialog dlg(this);
    dlg.exec();
}

void MainWindow::on_action_exportUsers_triggered()
{
    QFile file("export.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося створити export.txt");
        return;
    }
    QTextStream out(&file);
    out << "NetControl Pro — Список користувачів\n";
    out << "Дата: " << QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss") << "\n";
    out << QString("%-5s  %-30s  %s\n").arg("ID").arg("Логін").arg("Роль");
    out << QString(50, '-') << "\n";

    QSqlQuery q("SELECT user_id, username, role FROM Users ORDER BY username");
    while (q.next()) {
        out << QString("%-5s  %-30s  %s\n")
                .arg(q.value(0).toString())
                .arg(q.value(1).toString())
                .arg(q.value(2).toString());
    }
    file.close();
    QMessageBox::information(this, "Експорт", "Файл export.txt успішно створено.");
}

// ── Users ─────────────────────────────────────────────────────────────────────

void MainWindow::loadUsers()
{
    ui->tableUsers->setRowCount(0);
    ui->tableUsers->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableUsers->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableUsers->horizontalHeader()->setStretchLastSection(true);

    QSqlQuery q;
    if (!q.exec("SELECT user_id, username, role FROM Users ORDER BY username")) {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
        return;
    }
    int row = 0;
    while (q.next()) {
        ui->tableUsers->insertRow(row);
        for (int i = 0; i < 3; ++i)
            ui->tableUsers->setItem(row, i, new QTableWidgetItem(q.value(i).toString()));
        row++;
    }
}

void MainWindow::on_pushButton_addUser_clicked()
{
    bool ok;
    QString login = QInputDialog::getText(this, "Новий користувач", "Логін:", QLineEdit::Normal, "", &ok);
    if (!ok || login.trimmed().isEmpty()) return;

    QString pass = QInputDialog::getText(this, "Новий користувач", "Пароль:", QLineEdit::Password, "", &ok);
    if (!ok || pass.isEmpty()) return;

    QStringList roles = {"Менеджер", "Адміністратор"};
    QString role = QInputDialog::getItem(this, "Новий користувач", "Роль:", roles, 0, false, &ok);
    if (!ok) return;

    QSqlQuery q;
    q.prepare("INSERT INTO Users (username, password_hash, role) VALUES (:u, :p, :r)");
    q.bindValue(":u", login.trimmed());
    q.bindValue(":p", pass);
    q.bindValue(":r", role);
    if (q.exec()) {
        loadUsers();
        populateUserFilter();
    } else {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
    }
}

void MainWindow::on_pushButton_delUser_clicked()
{
    int row = ui->tableUsers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Видалення", "Виберіть користувача для видалення!");
        return;
    }
    QString login = ui->tableUsers->item(row, 1)->text();
    if (login == m_username) {
        QMessageBox::warning(this, "Помилка", "Не можна видалити поточного користувача!");
        return;
    }
    if (QMessageBox::question(this, "Підтвердження",
            QString("Видалити користувача «%1»?").arg(login)) != QMessageBox::Yes)
        return;
    int id = ui->tableUsers->item(row, 0)->text().toInt();
    QSqlQuery q;
    q.prepare("DELETE FROM Users WHERE user_id = :id");
    q.bindValue(":id", id);
    if (q.exec()) {
        loadUsers();
        populateUserFilter();
    } else {
        QMessageBox::critical(this, "Помилка", q.lastError().text());
    }
}

