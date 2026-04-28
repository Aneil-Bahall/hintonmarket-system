#include "UserTypeWindow.h"
#include "StartupWindow.h"

UserTypeWindow::UserTypeWindow(const QString &username,
                               const QString &role,
                               StartupWindow *startup,
                               QWidget *parent)
    : QMainWindow(parent), startupWindow(startup)
{
    setWindowTitle("HintonMarket Deliverable 2");
    resize(900, 520);
    setMinimumSize(760, 460);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(28, 28, 28, 28);
    layout->setSpacing(16);

    titleLabel = new QLabel("HintonMarket", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 30px; font-weight: 700; color: white;");

    roleLabel = new QLabel("Logged in as: " + username + " (" + role + ")", this);
    roleLabel->setAlignment(Qt::AlignCenter);
    roleLabel->setStyleSheet("font-size: 16px; color: #d8dee8;");

    messageLabel = new QLabel(role + " features are not implemented in Deliverable 2.", this);
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setWordWrap(true);
    messageLabel->setStyleSheet(
        "background-color: #2a2f38; border: 1px solid #3a4250; "
        "border-radius: 12px; padding: 24px; font-size: 15px; color: #f4f6f8;");

    logoutButton = new QPushButton("Logout", this);
    logoutButton->setCursor(Qt::PointingHandCursor);
    logoutButton->setStyleSheet(
        "QPushButton { background-color: #4a515d; color: white; border: none; "
        "border-radius: 10px; min-height: 44px; font-weight: 700; padding: 10px 18px; }"
        "QPushButton:hover { background-color: #5a6270; }"
    );

    centralWidget->setStyleSheet("background-color: #1f232a; color: white; font-family: Arial;");

    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addWidget(roleLabel);
    layout->addWidget(messageLabel);
    layout->addStretch();
    layout->addWidget(logoutButton);

    connect(logoutButton, &QPushButton::clicked, this, [this]() {
        if (startupWindow != nullptr) {
            startupWindow->showStartupScreen();
        }
        close();
    });
}