#include "VendorDashboardWindow.h"
#include "StartupWindow.h"

#include <QMessageBox>

VendorDashboardWindow::VendorDashboardWindow(SystemController *controller,
                                             const Vendor &vendor,
                                             StartupWindow *startup,
                                             QWidget *parent)
    : QMainWindow(parent),
      vendor(vendor),
      systemController(controller),
      browseDatesWindow(nullptr),
      startupWindow(startup)
{
    setWindowTitle("HintonMarket Deliverable 2");
    resize(1280, 760);
    setMinimumSize(1100, 680);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setContentsMargins(20, 20, 20, 20);
    rootLayout->setSpacing(14);

    QHBoxLayout *topBar = new QHBoxLayout();
    headerLabel = new QLabel(
        QString("%1 (%2)").arg(vendor.getOwnerName(), vendor.getVendorCategory()),
        this);
    headerLabel->setObjectName("pageTitle");

    subHeaderLabel = new QLabel("Vendor dashboard", this);
    subHeaderLabel->setObjectName("pageSubtitle");

    QVBoxLayout *titleBlock = new QVBoxLayout();
    titleBlock->setSpacing(2);
    titleBlock->addWidget(headerLabel);
    titleBlock->addWidget(subHeaderLabel);

    logoutButton = new QPushButton("Logout", this);
    logoutButton->setObjectName("secondaryButton");
    logoutButton->setCursor(Qt::PointingHandCursor);
    logoutButton->setFixedWidth(120);

    topBar->addLayout(titleBlock);
    topBar->addStretch();
    topBar->addWidget(logoutButton);

    QFrame *overviewCard = new QFrame(this);
    overviewCard->setObjectName("card");
    QVBoxLayout *overviewLayout = new QVBoxLayout(overviewCard);
    overviewLayout->setContentsMargins(16, 16, 16, 16);
    overviewLayout->setSpacing(10);

    QLabel *overviewTitle = new QLabel("Quick Overview", this);
    overviewTitle->setObjectName("sectionTitle");

    bookingLabel = new QLabel(this);
    waitlistLabel = new QLabel(this);
    categoryLabel = new QLabel("Category: " + vendor.getVendorCategory(), this);

    overviewLayout->addWidget(overviewTitle);
    overviewLayout->addWidget(bookingLabel);
    overviewLayout->addWidget(waitlistLabel);
    overviewLayout->addWidget(categoryLabel);

    QHBoxLayout *actionsLayout = new QHBoxLayout();
    actionsLayout->setSpacing(12);

    browseDatesButton = new QPushButton("Open Schedule", this);
    browseDatesButton->setObjectName("primaryButton");
    browseDatesButton->setCursor(Qt::PointingHandCursor);

    cancelBookingButton = new QPushButton("Cancel Booking", this);
    cancelBookingButton->setObjectName("secondaryButton");
    cancelBookingButton->setCursor(Qt::PointingHandCursor);

    cancelWaitlistButton = new QPushButton("Cancel Waitlist", this);
    cancelWaitlistButton->setObjectName("secondaryButton");
    cancelWaitlistButton->setCursor(Qt::PointingHandCursor);

    actionsLayout->addWidget(browseDatesButton);
    actionsLayout->addWidget(cancelBookingButton);
    actionsLayout->addWidget(cancelWaitlistButton);

    QHBoxLayout *contentRow = new QHBoxLayout();
    contentRow->setSpacing(14);

    QFrame *businessCard = new QFrame(this);
    businessCard->setObjectName("card");
    QVBoxLayout *businessLayout = new QVBoxLayout(businessCard);
    businessLayout->setContentsMargins(16, 16, 16, 16);
    businessLayout->setSpacing(8);

    QLabel *businessTitle = new QLabel("Business Information", this);
    businessTitle->setObjectName("sectionTitle");

    businessInfoValue = new QLabel(this);
    businessInfoValue->setWordWrap(true);
    businessInfoValue->setTextFormat(Qt::RichText);

    businessLayout->addWidget(businessTitle);
    businessLayout->addWidget(businessInfoValue);
    businessLayout->addStretch();

    QFrame *complianceCard = new QFrame(this);
    complianceCard->setObjectName("card");
    QVBoxLayout *complianceLayout = new QVBoxLayout(complianceCard);
    complianceLayout->setContentsMargins(16, 16, 16, 16);
    complianceLayout->setSpacing(8);

    QLabel *complianceTitle = new QLabel("Compliance Documents", this);
    complianceTitle->setObjectName("sectionTitle");

    complianceValue = new QLabel(this);
    complianceValue->setWordWrap(true);
    complianceValue->setTextFormat(Qt::RichText);

    complianceLayout->addWidget(complianceTitle);
    complianceLayout->addWidget(complianceValue);
    complianceLayout->addStretch();

    contentRow->addWidget(businessCard, 1);
    contentRow->addWidget(complianceCard, 1);

    QFrame *notificationsCard = new QFrame(this);
    notificationsCard->setObjectName("card");
    QVBoxLayout *notificationLayout = new QVBoxLayout(notificationsCard);
    notificationLayout->setContentsMargins(16, 16, 16, 16);
    notificationLayout->setSpacing(8);

    QLabel *notificationsTitle = new QLabel("Notifications", this);
    notificationsTitle->setObjectName("sectionTitle");

    notificationBox = new QTextEdit(this);
    notificationBox->setReadOnly(true);
    notificationBox->setMinimumHeight(210);

    notificationLayout->addWidget(notificationsTitle);
    notificationLayout->addWidget(notificationBox);

    rootLayout->addLayout(topBar);
    rootLayout->addWidget(overviewCard);
    rootLayout->addLayout(actionsLayout);
    rootLayout->addLayout(contentRow);
    rootLayout->addWidget(notificationsCard, 1);

    businessInfoValue->setText(
        QString("<b>Business:</b> %1<br>"
                "<b>Owner:</b> %2<br>"
                "<b>Email:</b> %3<br>"
                "<b>Phone:</b> %4<br>"
                "<b>Address:</b> %5<br>"
                "<b>Category:</b> %6")
            .arg(vendor.getBusinessName(),
                 vendor.getOwnerName(),
                 vendor.getEmail(),
                 vendor.getPhone(),
                 vendor.getMailingAddress(),
                 vendor.getVendorCategory())
    );

    complianceValue->setText(
        QString("<b>%1</b><br>"
                "Number: %2<br>"
                "Expiry: %3<br><br>"
                "<b>%4</b><br>"
                "Number: %5<br>"
                "Expiry: %6")
            .arg(vendor.getDocumentType1(),
                 vendor.getDocumentNumber1(),
                 vendor.getExpiryDate1(),
                 vendor.getDocumentType2(),
                 vendor.getDocumentNumber2(),
                 vendor.getExpiryDate2())
    );

    applyStyles();
    refreshDashboard();

    connect(browseDatesButton, &QPushButton::clicked, this, [this]() {
    if (browseDatesWindow == nullptr) {
        browseDatesWindow = new BrowseDatesWindow(
            systemController,
            this->vendor.getUsername(),
            this->vendor.getVendorCategory(),
            this
        );

        connect(browseDatesWindow, &BrowseDatesWindow::dataChanged,
                this, [this]() {
                    refreshDashboard();
                });

        connect(browseDatesWindow, &QObject::destroyed, this, [this]() {
            browseDatesWindow = nullptr;
        });
    }

    browseDatesWindow->show();
    browseDatesWindow->raise();
    browseDatesWindow->activateWindow();
});

    connect(cancelBookingButton, &QPushButton::clicked, this, [this]() {
        handleCancelBooking();
    });

    connect(cancelWaitlistButton, &QPushButton::clicked, this, [this]() {
        handleCancelWaitlist();
    });

    connect(logoutButton, &QPushButton::clicked, this, [this]() {
        if (browseDatesWindow != nullptr) {
            browseDatesWindow->close();
            browseDatesWindow = nullptr;
        }

        if (startupWindow != nullptr) {
            startupWindow->showStartupScreen();
        }

        close();
    });
}

void VendorDashboardWindow::applyStyles()
{
    centralWidget->setStyleSheet(R"(
        QWidget {
            background-color: #1f232a;
            color: #f4f6f8;
            font-family: "Arial";
            font-size: 14px;
        }

        #pageTitle {
            font-size: 28px;
            font-weight: 700;
            color: #ffffff;
        }

        #pageSubtitle {
            color: #aeb7c4;
            font-size: 13px;
        }

        #card {
            background-color: #2a2f38;
            border: 1px solid #3a4250;
            border-radius: 12px;
        }

        #sectionTitle {
            font-size: 15px;
            font-weight: 700;
            color: #ffffff;
        }

        QTextEdit {
            background-color: #171b21;
            border: 1px solid #3a4250;
            border-radius: 10px;
            padding: 10px;
            color: #f4f6f8;
        }

        QPushButton {
            min-height: 44px;
            border-radius: 10px;
            font-weight: 700;
            padding: 10px 14px;
            border: none;
        }

        QPushButton#primaryButton {
            background-color: #2e8b57;
            color: white;
        }

        QPushButton#primaryButton:hover {
            background-color: #379d64;
        }

        QPushButton#secondaryButton {
            background-color: #4a515d;
            color: white;
        }

        QPushButton#secondaryButton:hover {
            background-color: #5a6270;
        }
    )");
}

void VendorDashboardWindow::refreshDashboard()
{
    QString bookingDate = systemController->getVendorBookingDate(vendor.getUsername());

    if (bookingDate == "None") {
        bookingLabel->setText("No active stall booking.");
    } else {
        bookingLabel->setText("Active booking: " + bookingDate);
    }

    QString waitlistDate = systemController->getVendorWaitlistDate(vendor.getUsername());

    if (waitlistDate == "None") {
        waitlistLabel->setText("Waitlists: 0");
    } else {
        int position = systemController->getVendorWaitlistPosition(vendor.getUsername());
        waitlistLabel->setText(
            QString("Waitlist: %1  |  Position: %2")
                .arg(waitlistDate)
                .arg(position)
        );
    }

    QString notificationsText =
        systemController->getAllNotificationsForVendor(vendor.getUsername());

    if (notificationsText == "None") {
        notificationBox->setPlainText("System Notifications:\nNone");
    } else {
        notificationBox->setPlainText("System Notifications:\n" + notificationsText);
    }
}

void VendorDashboardWindow::handleCancelBooking()
{
    if (!systemController->vendorHasBooking(vendor.getUsername())) {
        QMessageBox::warning(this, "Cancellation Error",
                             "You do not have an active booking to cancel.");
        return;
    }

    bool success = systemController->cancelBooking(vendor.getUsername());

    if (success) {
        QMessageBox::information(this, "Cancellation Successful",
                                 "Your stall booking has been cancelled.");
        refreshDashboard();
    } else {
        QMessageBox::critical(this, "Cancellation Failed",
                              "Unable to cancel the booking.");
    }
}

void VendorDashboardWindow::handleCancelWaitlist()
{
    if (!systemController->vendorIsWaitlisted(vendor.getUsername())) {
        QMessageBox::warning(this, "Waitlist Cancellation Error",
                             "You do not have an active waitlist to cancel.");
        return;
    }

    bool success = systemController->cancelWaitlist(vendor.getUsername());

    if (success) {
        QMessageBox::information(this, "Waitlist Cancellation Successful",
                                 "Your waitlist placement has been cancelled.");
        refreshDashboard();
    } else {
        QMessageBox::critical(this, "Waitlist Cancellation Failed",
                              "Unable to cancel the waitlist placement.");
    }
}