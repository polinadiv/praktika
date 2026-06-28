#include "userwindow.h"
#include "ui_userwindow.h"
#include <QSqlQuery>

UserWindow::UserWindow(QWidget *parent) : QWidget(parent), ui(new Ui::UserWindow) {
    ui->setupUi(this);
    this->setWindowTitle("NetControl Pro - Робоче місце Менеджера");
    ui->tableSubscribers->setColumnCount(4);
    ui->tableSubscribers->setHorizontalHeaderLabels({"ID", "ПІБ", "Телефон", "Адреса"});
    loadData();
}

UserWindow::~UserWindow() { delete ui; }

void UserWindow::loadData() {
    ui->tableSubscribers->setRowCount(0);
    QSqlQuery q("SELECT subscriber_id, full_name, phone, address FROM Subscribers");
    int row = 0;
    while(q.next()) {
        ui->tableSubscribers->insertRow(row);
        for(int i=0; i<4; ++i) ui->tableSubscribers->setItem(row, i, new QTableWidgetItem(q.value(i).toString()));
        row++;
    }
}

void UserWindow::on_lineEdit_search_textChanged(const QString &text) {
    for(int i = 0; i < ui->tableSubscribers->rowCount(); ++i) {
        bool match = ui->tableSubscribers->item(i, 1)->text().contains(text, Qt::CaseInsensitive);
        ui->tableSubscribers->setRowHidden(i, !match);
    }
}
