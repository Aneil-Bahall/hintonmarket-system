#include "OperatorDashboardWindow.h"
#include "StartupWindow.h"

#include <QMessageBox>
#include <QStringList>

OperatorDashboardWindow::OperatorDashboardWindow(SystemController *systemController,
                                                 StartupWindow *startupWindow,
                                                 QWidget *parent)
    : QMainWindow(parent),
      systemController(systemController),
      startupWindow(startupWindow)
{
    setWindowTitle("HintonMarket Market Operator Dashboard");
    resize(980, 650);
    setMinimumSize(860, 560);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setContentsMargins(24, 24, 24, 24);
    rootLayout->setSpacing(14);

    titleLabel = new QLabel("Market Operator Dashboard", this);
    subtitleLabel = new QLabel("Manage vendor bookings and waitlists on behalf of vendors.", this);

    vendorDropdown = new QComboBox(this);
    dateDropdown = new QComboBox(this);
    vendorDropdown->setEditable(false);
    dateDropdown->setEditable(false);

    bookButton = new QPushButton("Book Stall For Vendor", this);
    cancelBookingButton = new QPushButton("Cancel Vendor Booking", this);
    removeWaitlistButton = new QPushButton("Remove Vendor From Waitlist", this);
    refreshButton = new QPushButton("Refresh", this);
    logoutButton = new QPushButton("Logout", this);

    statusBox = new QTextEdit(this);
    statusBox->setReadOnly(true);

    QHBoxLayout *selectorsLayout = new QHBoxLayout();
    QVBoxLayout *vendorLayout = new QVBoxLayout();
    QVBoxLayout *dateLayout = new QVBoxLayout();
    QLabel *vendorLabel = new QLabel("Vendor", this);
    QLabel *dateLabel = new QLabel("Market Date", this);
    vendorLayout->addWidget(vendorLabel);
    vendorLayout->addWidget(vendorDropdown);
    dateLayout->addWidget(dateLabel);
    dateLayout->addWidget(dateDropdown);
    selectorsLayout->addLayout(vendorLayout);
    selectorsLayout->addLayout(dateLayout);

    QHBoxLayout *buttonRow = new QHBoxLayout();
    buttonRow->setSpacing(10);
    buttonRow->addWidget(bookButton);
    buttonRow->addWidget(cancelBookingButton);
    buttonRow->addWidget(removeWaitlistButton);
    buttonRow->addWidget(refreshButton);

    rootLayout->addWidget(titleLabel);
    rootLayout->addWidget(subtitleLabel);
    rootLayout->addLayout(selectorsLayout);
    rootLayout->addLayout(buttonRow);
    rootLayout->addWidget(statusBox, 1);
    rootLayout->addWidget(logoutButton);

    applyStyles();
    populateControls();
    refreshStatusSummary();

    connect(bookButton, &QPushButton::clicked, this, &OperatorDashboardWindow::handleBookForVendor);
    connect(cancelBookingButton, &QPushButton::clicked, this, &OperatorDashboardWindow::handleCancelBookingForVendor);
    connect(removeWaitlistButton, &QPushButton::clicked, this, &OperatorDashboardWindow::handleRemoveWaitlistForVendor);
    connect(refreshButton, &QPushButton::clicked, this, [this]() {
        this->systemController->reloadFromDatabase();
        populateControls();
        refreshStatusSummary();
    });
    connect(logoutButton, &QPushButton::clicked, this, [this]() {
       if (this->startupWindow != nullptr) {
    this->startupWindow->showStartupScreen();
    }
        close();
    });
}

void OperatorDashboardWindow::populateControls()
{
    const QString currentVendor = vendorDropdown->currentText();
    const QString currentDate = dateDropdown->currentText();

    vendorDropdown->clear();
    dateDropdown->clear();

    vendorDropdown->addItems(systemController->getVendorUsernames());
    dateDropdown->addItems(systemController->getMarketDateStrings());

    int vendorIndex = vendorDropdown->findText(currentVendor);
    if (vendorIndex >= 0) {
        vendorDropdown->setCurrentIndex(vendorIndex);
    }

    int dateIndex = dateDropdown->findText(currentDate);
    if (dateIndex >= 0) {
        dateDropdown->setCurrentIndex(dateIndex);
    }
}

void OperatorDashboardWindow::refreshStatusSummary()
{
    QStringList lines;
    lines << "Vendor status summary:" << "";

    const QVector<Vendor> vendors = systemController->getVendors();
    for (const Vendor &vendor : vendors) {
        QString booking = systemController->getVendorBookingDate(vendor.getUsername());
        QString waitlistDate = systemController->getVendorWaitlistDate(vendor.getUsername());
        int waitlistPosition = systemController->getVendorWaitlistPosition(vendor.getUsername());

        lines << QString("%1 (%2)")
                     .arg(vendor.getUsername(), vendor.getVendorCategory());
        lines << QString("  Booking: %1").arg(booking);

        if (waitlistDate != "None" && waitlistPosition > 0) {
            lines << QString("  Waitlist: %1 (Position %2)")
                         .arg(waitlistDate)
                         .arg(waitlistPosition);
        } else {
            lines << "  Waitlist: None";
        }

        lines << "";
    }

    statusBox->setPlainText(lines.join("\n"));
}

void OperatorDashboardWindow::handleBookForVendor()
{
    const QString vendorUsername = vendorDropdown->currentText();
    const QString marketDate = dateDropdown->currentText();
    QString errorMessage;

    if (systemController->bookStallForVendorByOperator(vendorUsername, marketDate, &errorMessage)) {
        QMessageBox::information(this,
                                 "Booking Successful",
                                 QString("Booked %1 for %2.").arg(vendorUsername, marketDate));
        populateControls();
        refreshStatusSummary();
        return;
    }

    QMessageBox::warning(this, "Booking Failed", errorMessage);
}

void OperatorDashboardWindow::handleCancelBookingForVendor()
{
    const QString vendorUsername = vendorDropdown->currentText();
    QString errorMessage;

    if (systemController->cancelVendorBookingByOperator(vendorUsername, &errorMessage)) {
        QMessageBox::information(this,
                                 "Booking Cancelled",
                                 QString("Cancelled the active booking for %1.").arg(vendorUsername));
        populateControls();
        refreshStatusSummary();
        return;
    }

    QMessageBox::warning(this, "Cancellation Failed", errorMessage);
}

void OperatorDashboardWindow::handleRemoveWaitlistForVendor()
{
    const QString vendorUsername = vendorDropdown->currentText();
    const QString marketDate = dateDropdown->currentText();
    QString errorMessage;

    if (systemController->removeVendorFromWaitlistByOperator(vendorUsername, marketDate, &errorMessage)) {
        QMessageBox::information(this,
                                 "Waitlist Removed",
                                 QString("Removed %1 from the waitlist for %2.").arg(vendorUsername, marketDate));
        populateControls();
        refreshStatusSummary();
        return;
    }

    QMessageBox::warning(this, "Removal Failed", errorMessage);
}

void OperatorDashboardWindow::applyStyles()
{
    centralWidget->setStyleSheet(R"(
        QWidget {
            background-color: #1f232a;
            color: #f3f5f7;
            font-family: Arial;
            font-size: 14px;
        }
        QLabel {
            color: #f3f5f7;
        }
        QComboBox, QTextEdit {
            background-color: #171b21;
            color: #f3f5f7;
            border: 1px solid #39404d;
            border-radius: 10px;
            padding: 8px;
        }
        QPushButton {
            min-height: 42px;
            border: none;
            border-radius: 10px;
            padding: 10px 14px;
            font-weight: 700;
            background-color: #4a515d;
            color: white;
        }
        QPushButton:hover {
            background-color: #5a6270;
        }
    )");

    titleLabel->setStyleSheet("font-size: 28px; font-weight: 700;");
    subtitleLabel->setStyleSheet("color: #d7dce3; margin-bottom: 6px;");
    bookButton->setStyleSheet("background-color: #2e8b57; color: white; font-weight: 700; border-radius: 10px; min-height: 42px;");
}
