#include "StartupWindow.h"

#include <QMessageBox>
#include <QFont>
#include <QPixmap>
#include <QSizePolicy>
#include <QLineEdit>
#include <QIcon>

StartupWindow::StartupWindow(QWidget *parent)
    : QMainWindow(parent), dashboardWindow(nullptr), userTypeWindow(nullptr), operatorDashboardWindow(nullptr)
{
    setWindowTitle("HintonMarket Login");
    setWindowIcon(QIcon(":/hintonmarketlogo.png"));
    resize(800, 600);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QHBoxLayout(centralWidget);
    layout = new QVBoxLayout();
    layout->setSpacing(15);

    imageLabel = new QLabel(this);
    QPixmap marketPixmap(":/farmers-market.png");
    imageLabel->setPixmap(marketPixmap.scaled(500, 600, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    imageLabel->setScaledContents(false);
    imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    imageLabel->setMinimumWidth(320);
    imageLabel->setAlignment(Qt::AlignCenter);

    logoLabel = new QLabel(this);
    QPixmap logoPixmap(":/hintonmarkethome.png");
    logoLabel->setPixmap(logoPixmap.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logoLabel->setMaximumHeight(150);
    logoLabel->setMaximumWidth(150);
    logoLabel->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(imageLabel);

    titleLabel = new QLabel("Sign in to HintonMarket", this);
    titleLabel->setAlignment(Qt::AlignCenter);

    QFont titleFont("Noto Sans", 20, QFont::Bold);
    titleLabel->setFont(titleFont);

    usernameDropdown = new QComboBox(this);
    usernameDropdown->setEditable(true);
    usernameDropdown->setInsertPolicy(QComboBox::NoInsert);
    usernameDropdown->setMaxVisibleItems(10);

    usernameDropdown->addItem("food_vendor_1");
    usernameDropdown->addItem("food_vendor_2");
    usernameDropdown->addItem("food_vendor_3");
    usernameDropdown->addItem("food_vendor_4");
    usernameDropdown->addItem("artisan_vendor_1");
    usernameDropdown->addItem("artisan_vendor_2");
    usernameDropdown->addItem("artisan_vendor_3");
    usernameDropdown->addItem("artisan_vendor_4");
    usernameDropdown->addItem("market_operator");
    usernameDropdown->addItem("system_admin");

    usernameDropdown->setCurrentIndex(-1);
    usernameDropdown->lineEdit()->setPlaceholderText("Type or select a username");

    loginButton = new QPushButton("Login", this);
    loginButton->setStyleSheet("background-color:#4F8A4B; font-weight:bold; color:white");

    layout->addStretch();
    layout->addWidget(logoLabel, 0, Qt::AlignCenter);
    layout->addWidget(titleLabel);
    layout->addWidget(usernameDropdown);
    layout->addWidget(loginButton);
    layout->addStretch();

    mainLayout->addLayout(layout);

    mainLayout->setStretch(0, 1);
    mainLayout->setStretch(1, 1);

    connect(loginButton, &QPushButton::clicked, this, [this]() {
        handleLogin();
    });

    connect(usernameDropdown->lineEdit(), &QLineEdit::returnPressed, this, [this]() {
        handleLogin();
    });
}

void StartupWindow::handleLogin()
{
    QString username = usernameDropdown->currentText().trimmed();

    if (username.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a username.");
        return;
    }

    if (!loginController.isValidUser(username)) {
        QMessageBox::critical(this, "Login Failed", "Vendor/user does not exist.");
        return;
    }

    if (loginController.isVendor(username)) {
        Vendor vendor = loginController.getVendorByUsername(username);

        dashboardWindow = new VendorDashboardWindow(
            &systemController,
            vendor,
            this
        );

        dashboardWindow->show();
        hide();
        return;
    }

    User user = loginController.getOtherUserByUsername(username);

    if (user.getRole() == "Market Operator") {
        operatorDashboardWindow = new OperatorDashboardWindow(&systemController, this);
        operatorDashboardWindow->show();
        hide();
        return;
    }

    userTypeWindow = new UserTypeWindow(
        user.getUsername(),
        user.getRole(),
        this
    );

    userTypeWindow->show();
    hide();
}

void StartupWindow::showStartupScreen()
{
    usernameDropdown->setCurrentIndex(-1);
    usernameDropdown->setEditText("");
    show();
}