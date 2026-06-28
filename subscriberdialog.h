#ifndef SUBSCRIBERDIALOG_H
#define SUBSCRIBERDIALOG_H

#include <QDialog>

namespace Ui { class SubscriberDialog; }

class SubscriberDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SubscriberDialog(QWidget *parent = nullptr);
    ~SubscriberDialog();

    QString getName() const;
    int getAge() const;
    double getBalance() const;
    QString getTariff() const;

    void setData(const QString &n, int a, double b, const QString &t);

private:
    Ui::SubscriberDialog *ui;
};

#endif
