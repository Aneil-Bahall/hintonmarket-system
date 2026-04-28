#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QVector>
#include <QSqlDatabase>

#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/MarketDate.h"
#include "../model/Booking.h"
#include "../model/WaitlistEntry.h"
#include "../model/Notification.h"

class DatabaseManager
{
private:
    QSqlDatabase db;
    QString dbPath;

public:
    DatabaseManager(const QString &dbPath = "hintonMarket.sqlite3");

    bool openDatabase();
    void closeDatabase();

    bool createTables();
    bool seedDefaultDataIfNeeded();

    QVector<Vendor> loadVendors();
    QVector<User> loadOtherUsers();
    QVector<MarketDate> loadMarketDates();
    QVector<Booking> loadBookings();
    QVector<WaitlistEntry> loadWaitlistEntries();
    QVector<Notification> loadNotifications();

    bool insertBooking(const Booking &booking);
    bool deleteBooking(const QString &vendorUsername);

    bool insertWaitlistEntry(const WaitlistEntry &entry);
    bool deleteWaitlistEntry(const QString &vendorUsername);
    bool deleteWaitlistEntryByVendorAndDate(const QString &vendorUsername, const QString &marketDate);

    bool insertNotification(const Notification &notification);

    bool incrementBookedCount(const QString &marketDate, const QString &vendorCategory);
    bool decrementBookedCount(const QString &marketDate, const QString &vendorCategory);
};

#endif