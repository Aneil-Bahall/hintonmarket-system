#ifndef USERTYPEWINDOW_H
#define USERTYPEWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

class StartupWindow;

class UserTypeWindow : public QMainWindow
{
private:
    QWidget *centralWidget;
    QVBoxLayout *layout;
    QLabel *titleLabel;
    QLabel *roleLabel;
    QLabel *messageLabel;
    QPushButton *logoutButton;
    StartupWindow *startupWindow;

public:
    UserTypeWindow(const QString &username,
                      const QString &role,
                      StartupWindow *startupWindow,
                      QWidget *parent = nullptr);
};

#endif
