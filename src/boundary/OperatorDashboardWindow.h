#ifndef OPERATORDASHBOARDWINDOW_H
#define OPERATORDASHBOARDWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTextEdit>

#include "../control/SystemController.h"

class StartupWindow;

class OperatorDashboardWindow : public QMainWindow
{
    Q_OBJECT

private:
    QWidget *centralWidget;
    QVBoxLayout *rootLayout;

    QLabel *titleLabel;
    QLabel *subtitleLabel;

    QComboBox *vendorDropdown;
    QComboBox *dateDropdown;

    QPushButton *bookButton;
    QPushButton *cancelBookingButton;
    QPushButton *removeWaitlistButton;
    QPushButton *refreshButton;
    QPushButton *logoutButton;

    QTextEdit *statusBox;

    SystemController *systemController;
    StartupWindow *startupWindow;

    void populateControls();
    void refreshStatusSummary();
    void applyStyles();

private slots:
    void handleBookForVendor();
    void handleCancelBookingForVendor();
    void handleRemoveWaitlistForVendor();

public:
    OperatorDashboardWindow(SystemController *systemController,
                            StartupWindow *startupWindow,
                            QWidget *parent = nullptr);
};

#endif
