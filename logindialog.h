#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui { class LoginDialog; }

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();
    QString getUserRole() const;

private slots:
    void on_btnSignIn_clicked();
    void on_btnOpenRegister_clicked();

private:
    Ui::LoginDialog *ui;
    QString currentRole;
    static QMap<QString, QPair<QString, QString>> usersDatabase;
    friend class RegisterDialog;
};

#endif
