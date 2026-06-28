#include "subscriberdialog.h"
#include "ui_subscriberdialog.h"

SubscriberDialog::SubscriberDialog(QWidget *parent) :
    QDialog(parent), ui(new Ui::SubscriberDialog)
{
    ui->setupUi(this);
}

SubscriberDialog::~SubscriberDialog() { delete ui; }

QString SubscriberDialog::getName() const {
    return ui->lineEditName->text();
}
int SubscriberDialog::getAge() const {
    return ui->spinBoxAge->value();
}
double SubscriberDialog::getBalance() const {
    return ui->doubleSpinBoxBalance->value();
}
QString SubscriberDialog::getTariff() const {
    return ui->comboBoxTariff->currentText();
}

void SubscriberDialog::setData(const QString &n, int a, double b, const QString &t) {
    ui->lineEditName->setText(n);
    ui->spinBoxAge->setValue(a);
    ui->doubleSpinBoxBalance->setValue(b);
    ui->comboBoxTariff->setCurrentText(t);
}
