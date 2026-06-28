#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QWidget>

namespace Ui { class UserWindow; }

class UserWindow : public QWidget {
    Q_OBJECT
public:
    explicit UserWindow(QWidget *parent = nullptr);
    ~UserWindow();
private slots:
    void loadData();
    void on_lineEdit_search_textChanged(const QString &text);
private:
    Ui::UserWindow *ui;
};
#endif
