#ifndef AUTHWINDOW_H
#define AUTHWINDOW_H

#include <QDialog>
#include <QString>

class BaseUser {
protected:
    QString username;
    QString role;
public:
    BaseUser(QString name, QString r) : username(name), role(r) {}
    virtual ~BaseUser() {}
    virtual bool isAdminRole() const = 0;

    QString getRole() const {
        return role;
    }
    QString getUsername() const {
        return username;
    }
};
class AdminSession : public BaseUser {
public:
    AdminSession(QString name) : BaseUser(name, "Адміністратор") {}
    bool isAdminRole() const override {
        return true;
    }
};
class ManagerSession : public BaseUser {
public:
    ManagerSession(QString name, QString roleName) : BaseUser(name, roleName) {}
    bool isAdminRole() const override {
        return false;
    }
};
namespace Ui { class AuthWindow; }

class AuthWindow : public QDialog {
    Q_OBJECT

public:
    explicit AuthWindow(QWidget *parent = nullptr);
    ~AuthWindow();
    bool isUserAdmin() const {
        return m_isAdmin;
    }
    QString getUsername() const {
        return m_username;
    }

private slots:
    void on_pushButton_login_clicked();
    void on_pushButton_register_clicked();

private:
    Ui::AuthWindow *ui;
    bool m_isAdmin;
    QString m_username;
};

#endif
