#ifndef ADDPAYMENTDIALOG_H
#define ADDPAYMENTDIALOG_H

#include <QDialog>

namespace Ui { class AddPaymentDialog; }

class AddPaymentDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddPaymentDialog(const QString &username, QWidget *parent = nullptr);
    ~AddPaymentDialog();
private slots:
    void on_btnPay_clicked();
    void on_btnCancel_clicked();
private:
    Ui::AddPaymentDialog *ui;
    QString m_username;
};
#endif