#ifndef VENDORDASHBOARDWINDOW_H
#define VENDORDASHBOARDWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTextEdit>
#include <QFrame>
#include <QWidget>

#include "BrowseDatesWindow.h"
#include "../control/SystemController.h"
#include "../model/Vendor.h"

class StartupWindow;

class VendorDashboardWindow : public QMainWindow
{
private:
    QWidget *centralWidget;
    QVBoxLayout *rootLayout;

    QLabel *headerLabel;
    QLabel *subHeaderLabel;

    QPushButton *browseDatesButton;
    QPushButton *cancelBookingButton;
    QPushButton *cancelWaitlistButton;
    QPushButton *logoutButton;

    QLabel *bookingLabel;
    QLabel *waitlistLabel;
    QLabel *categoryLabel;

    QLabel *businessInfoValue;
    QLabel *complianceValue;

    QTextEdit *notificationBox;

    Vendor vendor;
    SystemController *systemController;
    BrowseDatesWindow *browseDatesWindow;
    StartupWindow *startupWindow;

    void refreshDashboard();
    void handleCancelBooking();
    void handleCancelWaitlist();
    void applyStyles();

public:
    VendorDashboardWindow(SystemController *systemController,
                          const Vendor &vendor,
                          StartupWindow *startupWindow,
                          QWidget *parent = nullptr);
};

#endif