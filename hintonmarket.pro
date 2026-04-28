QT += core gui widgets sql

CONFIG += c++17

TEMPLATE = app
TARGET = hintonmarket

SOURCES += \
    src/main.cpp \
    src/boundary/StartupWindow.cpp \
    src/boundary/VendorDashboardWindow.cpp \
    src/boundary/BrowseDatesWindow.cpp \
    src/boundary/UserTypeWindow.cpp \
    src/boundary/OperatorDashboardWindow.cpp \
    src/control/DatabaseManager.cpp

HEADERS += \
    src/model/User.h \
    src/model/Vendor.h \
    src/model/MarketDate.h \
    src/model/Booking.h \
    src/model/WaitlistEntry.h \
    src/model/Notification.h \
    src/control/LoginController.h \
    src/control/SystemController.h \
    src/control/DatabaseManager.h \
    src/boundary/StartupWindow.h \
    src/boundary/VendorDashboardWindow.h \
    src/boundary/BrowseDatesWindow.h \
    src/boundary/UserTypeWindow.h \
    src/boundary/OperatorDashboardWindow.h

RESOURCES += resources.qrc
copydb.commands = test -f $$OUT_PWD/hintonMarket.sqlite3 || cp $$PWD/hintonMarket.sqlite3 $$OUT_PWD/
QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb
