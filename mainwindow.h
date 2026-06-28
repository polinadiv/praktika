#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &username, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Menu
    void on_action_4_triggered();
    // Subscribers tab
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_lineEdit_searchSub_textChanged(const QString &text);
    void loadSubscribers();
    // Tariffs tab
    void on_pushButton_addTariff_clicked();
    void on_pushButton_delTariff_clicked();
    void loadTariffTable();
    // Payments tab
    void on_pushButton_addPayment_clicked();
    void on_comboBox_filterUser_currentIndexChanged(int index);
    void loadPayments();
    void populateUserFilter();
    // Users tab
    void on_pushButton_addUser_clicked();
    void on_pushButton_delUser_clicked();
    void loadUsers();
    // Menu
    void on_action_exportUsers_triggered();

private:
    Ui::MainWindow *ui;
    QString m_username;
};

#endif

