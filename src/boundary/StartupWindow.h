#ifndef STARTUPWINDOW_H
#define STARTUPWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

#include "../control/LoginController.h"
#include "../control/SystemController.h"
#include "VendorDashboardWindow.h"
#include "UserTypeWindow.h"
#include "OperatorDashboardWindow.h"

class StartupWindow : public QMainWindow
{
private:
    QWidget *centralWidget;
    QHBoxLayout *mainLayout;
    QVBoxLayout *layout;

    QLabel *imageLabel;
    QLabel *logoLabel;
    QLabel *titleLabel;
    QComboBox *usernameDropdown;
    QPushButton *loginButton;

    LoginController loginController;
    SystemController systemController;
    VendorDashboardWindow *dashboardWindow;
    UserTypeWindow *userTypeWindow;
    OperatorDashboardWindow *operatorDashboardWindow;

    void handleLogin();

public:
    StartupWindow(QWidget *parent = nullptr);
    void showStartupScreen();
};

#endif