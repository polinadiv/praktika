#ifndef ADDSUBSCRIBERDIALOG_H
#define ADDSUBSCRIBERDIALOG_H

#include <QDialog>

namespace Ui { class AddSubscriberDialog; }

class AddSubscriberDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddSubscriberDialog(QWidget *parent = nullptr);
    ~AddSubscriberDialog();
private slots:
    void on_btnSave_clicked();
    void on_btnCancel_clicked();
private:
    Ui::AddSubscriberDialog *ui;
    void loadTariffs();
};
#endif
