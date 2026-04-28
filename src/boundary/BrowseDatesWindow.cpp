#include "BrowseDatesWindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

BrowseDatesWindow::BrowseDatesWindow(SystemController *systemController,
                                     const QString &username,
                                     const QString &category,
                                     QWidget *parent)
    : QMainWindow(parent),
      systemController(systemController),
      vendorUsername(username),
      vendorCategory(category)
{
    setWindowTitle("Market Schedule");
    resize(1280, 760);
    setMinimumSize(1100, 680);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(18, 18, 18, 18);
    mainLayout->setSpacing(16);

    QFrame *leftCard = new QFrame(this);
    leftCard->setObjectName("card");
    QVBoxLayout *leftLayout = new QVBoxLayout(leftCard);
    leftLayout->setContentsMargins(16, 16, 16, 16);
    leftLayout->setSpacing(12);

    QLabel *titleLabel = new QLabel("Market Schedule", this);
    titleLabel->setObjectName("pageTitle");

    datesTable = new QTableWidget(this);
    datesTable->setColumnCount(4);
    datesTable->setHorizontalHeaderLabels(
        {"Date", "Food Available", "Artisan Available", "Your Status"});
    datesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    datesTable->verticalHeader()->setVisible(false);
    datesTable->setShowGrid(false);
    datesTable->setAlternatingRowColors(true);
    datesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    datesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    datesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    datesTable->setMinimumWidth(700);

    leftLayout->addWidget(titleLabel);
    leftLayout->addWidget(datesTable, 1);

    QFrame *rightCard = new QFrame(this);
    rightCard->setObjectName("card");
    rightCard->setMinimumWidth(350);

    QVBoxLayout *rightLayout = new QVBoxLayout(rightCard);
    rightLayout->setContentsMargins(16, 16, 16, 16);
    rightLayout->setSpacing(12);

    detailsTitleLabel = new QLabel("Selected Date Details", this);
    detailsTitleLabel->setObjectName("sectionTitle");

    detailsBodyLabel = new QLabel("Select a row to view details.", this);
    detailsBodyLabel->setWordWrap(true);
    detailsBodyLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    bookButton = new QPushButton("Book Selected Date", this);
    bookButton->setObjectName("primaryButton");
    bookButton->setCursor(Qt::PointingHandCursor);

    joinWaitlistButton = new QPushButton("Join Waitlist", this);
    joinWaitlistButton->setObjectName("secondaryButton");
    joinWaitlistButton->setCursor(Qt::PointingHandCursor);

    cancelWaitlistButton = new QPushButton("Cancel Waitlist", this);
    cancelWaitlistButton->setObjectName("secondaryButton");
    cancelWaitlistButton->setCursor(Qt::PointingHandCursor);

    closeButton = new QPushButton("Back to Dashboard", this);
    closeButton->setObjectName("secondaryButton");
    closeButton->setCursor(Qt::PointingHandCursor);

    rightLayout->addWidget(detailsTitleLabel);
    rightLayout->addWidget(detailsBodyLabel);
    rightLayout->addSpacing(10);
    rightLayout->addWidget(bookButton);
    rightLayout->addWidget(joinWaitlistButton);
    rightLayout->addWidget(cancelWaitlistButton);
    rightLayout->addStretch();
    rightLayout->addWidget(closeButton);

    mainLayout->addWidget(leftCard, 3);
    mainLayout->addWidget(rightCard, 2);

    applyStyles();
    loadMarketDates();

    connect(datesTable, &QTableWidget::itemSelectionChanged, this, [this]() {
        updateSelectedDetails();
    });

    connect(bookButton, &QPushButton::clicked, this, [this]() {
        handleBooking();
    });

    connect(joinWaitlistButton, &QPushButton::clicked, this, [this]() {
        handleJoinWaitlist();
    });

    connect(cancelWaitlistButton, &QPushButton::clicked, this, [this]() {
        handleCancelWaitlist();
    });

    connect(closeButton, &QPushButton::clicked, this, [this]() {
        close();
    });
}

void BrowseDatesWindow::applyStyles()
{
    centralWidget->setStyleSheet(R"(
        QWidget {
            background-color: #1f232a;
            color: #f4f6f8;
            font-family: "Arial";
            font-size: 14px;
        }

        #card {
            background-color: #2a2f38;
            border: 1px solid #3a4250;
            border-radius: 12px;
        }

        #pageTitle {
            font-size: 26px;
            font-weight: 700;
            color: #ffffff;
        }

        #sectionTitle {
            font-size: 15px;
            font-weight: 700;
            color: #ffffff;
        }

        QTableWidget {
            background-color: #171b21;
            alternate-background-color: #1c2129;
            border: 1px solid #3a4250;
            border-radius: 10px;
            gridline-color: transparent;
            selection-background-color: #314a3c;
            selection-color: #ffffff;
        }

        QHeaderView::section {
            background-color: #232933;
            color: #e9eef5;
            border: none;
            padding: 10px;
            font-weight: 700;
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

void BrowseDatesWindow::loadMarketDates()
{
    QVector<MarketDate> &dates = systemController->getMarketDates();
    datesTable->clearContents();
    datesTable->setRowCount(dates.size());

    for (int i = 0; i < dates.size(); ++i) {
        const MarketDate &marketDate = dates[i];

        QString foodText = QString::number(marketDate.getFoodAvailable());
        QString artisanText = QString::number(marketDate.getArtisanAvailable());

        QString bookingStatus = "Available";
        if (systemController->getVendorBookingDate(vendorUsername) == marketDate.getDate()) {
            bookingStatus = "Booked";
        } else if (systemController->getVendorWaitlistDate(vendorUsername) == marketDate.getDate()) {
            int pos = systemController->getVendorWaitlistPosition(vendorUsername);
            bookingStatus = QString("Waitlist #%1").arg(pos);
        } else if (!systemController->isDateAvailable(marketDate.getDate(), vendorCategory)) {
            bookingStatus = "Full - Join Waitlist";
        }

        QTableWidgetItem *dateItem = new QTableWidgetItem(marketDate.getDate());
        QTableWidgetItem *foodItem = new QTableWidgetItem(foodText);
        QTableWidgetItem *artisanItem = new QTableWidgetItem(artisanText);
        QTableWidgetItem *statusItem = new QTableWidgetItem(bookingStatus);

        dateItem->setTextAlignment(Qt::AlignCenter);
        foodItem->setTextAlignment(Qt::AlignCenter);
        artisanItem->setTextAlignment(Qt::AlignCenter);
        statusItem->setTextAlignment(Qt::AlignCenter);

        if (bookingStatus == "Booked") {
            statusItem->setBackground(QColor("#365c44"));
        } else if (bookingStatus.startsWith("Waitlist")) {
            statusItem->setBackground(QColor("#6b5a2d"));
        } else if (bookingStatus.startsWith("Full")) {
            statusItem->setBackground(QColor("#5c2f36"));
        } else {
            statusItem->setBackground(QColor("#cfead0"));
            statusItem->setForeground(QBrush(QColor("#16311d")));
        }

        datesTable->setItem(i, 0, dateItem);
        datesTable->setItem(i, 1, foodItem);
        datesTable->setItem(i, 2, artisanItem);
        datesTable->setItem(i, 3, statusItem);
    }

    if (datesTable->rowCount() > 0) {
        datesTable->selectRow(0);
        updateSelectedDetails();
    }
}

void BrowseDatesWindow::updateSelectedDetails()
{
    int selectedRow = datesTable->currentRow();

    if (selectedRow < 0) {
        detailsBodyLabel->setText("Select a row to view details.");
        return;
    }

    QString selectedDate = datesTable->item(selectedRow, 0)->text();
    QString foodAvailable = datesTable->item(selectedRow, 1)->text();
    QString artisanAvailable = datesTable->item(selectedRow, 2)->text();
    QString yourStatus = datesTable->item(selectedRow, 3)->text();

    detailsBodyLabel->setText(
        QString("<b>Date:</b> %1<br><br>"
                "<b>Food stalls available:</b> %2<br>"
                "<b>Artisan stalls available:</b> %3<br>"
                "<b>Your status:</b> %4<br><br>"
                "Use the buttons below to book a stall or manage your waitlist.")
            .arg(selectedDate, foodAvailable, artisanAvailable, yourStatus));
}

void BrowseDatesWindow::handleBooking()
{
    int selectedRow = datesTable->currentRow();

    if (selectedRow < 0) {
        QMessageBox::warning(this, "Selection Error", "Please select a market date.");
        return;
    }

    QString selectedDate = datesTable->item(selectedRow, 0)->text();

    if (systemController->vendorHasBooking(vendorUsername)) {
        QMessageBox::warning(this, "Booking Error",
                             "You already have an active booking.");
        return;
    }

    bool success = systemController->bookStall(vendorUsername, vendorCategory, selectedDate);

    if (success) {
        QMessageBox::information(this, "Booking Successful",
                                 "You booked a stall for " + selectedDate + ".");
        loadMarketDates();
        emit dataChanged();
    } else {
        QMessageBox::critical(this, "Booking Failed",
                              "No stall is available for your category on that date.");
    }
}

void BrowseDatesWindow::handleJoinWaitlist()
{
    int selectedRow = datesTable->currentRow();

    if (selectedRow < 0) {
        QMessageBox::warning(this, "Selection Error", "Please select a market date.");
        return;
    }

    QString selectedDate = datesTable->item(selectedRow, 0)->text();

    bool success = systemController->joinWaitlist(vendorUsername, vendorCategory, selectedDate);

    if (success) {
        int position = systemController->getVendorWaitlistPosition(vendorUsername);
        QMessageBox::information(this, "Waitlist Joined",
                                 QString("You were added to the waitlist for %1.\nPosition: %2")
                                     .arg(selectedDate)
                                     .arg(position));
        loadMarketDates();
        emit dataChanged();
    } else {
        QMessageBox::warning(this, "Waitlist Error",
                             "You can only join the waitlist when the date is full for your category, and you cannot already have a booking or waitlist.");
    }
}

void BrowseDatesWindow::handleCancelWaitlist()
{
    if (!systemController->vendorIsWaitlisted(vendorUsername)) {
        QMessageBox::warning(this, "Waitlist Error",
                             "You do not currently have an active waitlist.");
        return;
    }

    bool success = systemController->cancelWaitlist(vendorUsername);

    if (success) {
        QMessageBox::information(this, "Waitlist Cancelled",
                                 "Your waitlist placement has been cancelled.");
        loadMarketDates();
        emit dataChanged();
    } else {
        QMessageBox::critical(this, "Cancellation Failed",
                              "Unable to cancel the waitlist placement.");
    }
}

void BrowseDatesWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    loadMarketDates();
}
