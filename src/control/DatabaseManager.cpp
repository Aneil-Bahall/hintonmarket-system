#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>
#include <QThread>

DatabaseManager::DatabaseManager(const QString &dbPath)
    : dbPath(dbPath)
{
}

bool DatabaseManager::openDatabase()
{
    if (QSqlDatabase::contains("hinton_connection")) {
        db = QSqlDatabase::database("hinton_connection");
    } else {
        db = QSqlDatabase::addDatabase("QSQLITE", "hinton_connection");
        db.setDatabaseName(dbPath);
    }

    if (!db.open()) {
        qDebug() << "Database open error:" << db.lastError().text();
        return false;
    }

    return true;
}

void DatabaseManager::closeDatabase()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool DatabaseManager::createTables()
{
    QSqlQuery query(db);

    bool ok = true;

    ok &= query.exec(
        "CREATE TABLE IF NOT EXISTS Users ("
        "username TEXT PRIMARY KEY,"
        "role TEXT NOT NULL,"
        "businessName TEXT,"
        "ownerName TEXT,"
        "email TEXT,"
        "phone TEXT,"
        "mailingAddress TEXT,"
        "vendorCategory TEXT,"
        "documentType1 TEXT,"
        "documentNumber1 TEXT,"
        "expiryDate1 TEXT,"
        "documentType2 TEXT,"
        "documentNumber2 TEXT,"
        "expiryDate2 TEXT"
        ")"
    );

    ok &= query.exec(
        "CREATE TABLE IF NOT EXISTS MarketSchedule ("
        "marketDate TEXT PRIMARY KEY,"
        "foodBooked INTEGER NOT NULL,"
        "artisanBooked INTEGER NOT NULL,"
        "maxFood INTEGER NOT NULL,"
        "maxArtisan INTEGER NOT NULL"
        ")"
    );

    ok &= query.exec(
        "CREATE TABLE IF NOT EXISTS Bookings ("
        "vendorUsername TEXT PRIMARY KEY,"
        "vendorCategory TEXT NOT NULL,"
        "marketDate TEXT NOT NULL"
        ")"
    );

    ok &= query.exec(
        "CREATE TABLE IF NOT EXISTS Waitinglists ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "vendorUsername TEXT NOT NULL,"
        "vendorCategory TEXT NOT NULL,"
        "marketDate TEXT NOT NULL"
        ")"
    );

    ok &= query.exec(
        "CREATE TABLE IF NOT EXISTS Notifications ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "vendorUsername TEXT NOT NULL,"
        "message TEXT NOT NULL"
        ")"
    );

    if (!ok) {
        qDebug() << "Create tables error:" << query.lastError().text();
    }

    return ok;
}

bool DatabaseManager::seedDefaultDataIfNeeded()
{
    QSqlQuery query(db);

    if (!query.exec("SELECT COUNT(*) FROM Users")) {
        qDebug() << "Seed check error:" << query.lastError().text();
        return false;
    }

    if (query.next() && query.value(0).toInt() > 0) {
        return true;
    }

    bool ok = true;

    ok &= query.exec(
        "INSERT INTO MarketSchedule VALUES "
        "('Week 1 - March 14, 2026', 0, 0, 2, 2),"
        "('Week 2 - March 21, 2026', 0, 0, 2, 2),"
        "('Week 3 - March 28, 2026', 0, 0, 2, 2),"
        "('Week 4 - April 4, 2026', 0, 0, 2, 2)"
    );

    ok &= query.exec(
        "INSERT INTO Users VALUES "
        "('food_vendor_1','Vendor','Island Spice Foods','Aneil Bahall','islandspice@example.com','613-555-0101','123 Bank St, Ottawa, ON','Food','Food Handling License','FHL-1001','2026-12-31','Liability Insurance Policy','LIP-2001','2026-11-30'),"
        "('food_vendor_2','Vendor','Trini Taste Kitchen','Malik James','trinitaste@example.com','613-555-0102','456 Elgin St, Ottawa, ON','Food','Food Handling License','FHL-1002','2026-10-15','Liability Insurance Policy','LIP-2002','2026-12-15'),"
        "('food_vendor_3','Vendor','Sunrise Bakes','Janelle Peters','sunrisebakes@example.com','613-555-0103','789 Rideau St, Ottawa, ON','Food','Food Handling License','FHL-1003','2026-09-20','Liability Insurance Policy','LIP-2003','2026-10-10'),"
        "('food_vendor_4','Vendor','Harvest Table Foods','Marcus Grant','harvesttable@example.com','613-555-0104','321 Somerset St, Ottawa, ON','Food','Food Handling License','FHL-1004','2026-08-31','Liability Insurance Policy','LIP-2004','2026-09-30'),"
        "('artisan_vendor_1','Vendor','Clay & Craft Studio','Nina Edwards','claycraft@example.com','613-555-0201','55 Preston St, Ottawa, ON','Artisan','Business Registration','BR-3001','2026-12-01','Vendor Insurance Policy','VIP-4001','2026-12-20'),"
        "('artisan_vendor_2','Vendor','Northern Threadworks','Leah Morris','threadworks@example.com','613-555-0202','88 Metcalfe St, Ottawa, ON','Artisan','Business Registration','BR-3002','2026-11-15','Vendor Insurance Policy','VIP-4002','2026-10-31'),"
        "('artisan_vendor_3','Vendor','Maple Wood Designs','Chris Lewis','maplewood@example.com','613-555-0203','12 Laurier Ave, Ottawa, ON','Artisan','Business Registration','BR-3003','2026-10-10','Vendor Insurance Policy','VIP-4003','2026-09-25'),"
        "('artisan_vendor_4','Vendor','Handmade Haven','Sophia King','handmadehaven@example.com','613-555-0204','77 Kent St, Ottawa, ON','Artisan','Business Registration','BR-3004','2026-09-01','Vendor Insurance Policy','VIP-4004','2026-08-15'),"
        "('market_operator','Market Operator','','','','','','','','','','','',''),"
        "('system_admin','System Administrator','','','','','','','','','','','','')"
    );

    if (!ok) {
        qDebug() << "Seed data error:" << query.lastError().text();
    }

    return ok;
}

QVector<Vendor> DatabaseManager::loadVendors()
{
    QVector<Vendor> vendors;
    QSqlQuery query(db);

    if (!query.exec("SELECT * FROM Users WHERE role = 'Vendor'")) {
        qDebug() << "Load vendors error:" << query.lastError().text();
        return vendors;
    }

    while (query.next()) {
        vendors.append(Vendor(
            query.value("username").toString(),
            query.value("businessName").toString(),
            query.value("ownerName").toString(),
            query.value("email").toString(),
            query.value("phone").toString(),
            query.value("mailingAddress").toString(),
            query.value("vendorCategory").toString(),
            query.value("documentType1").toString(),
            query.value("documentNumber1").toString(),
            query.value("expiryDate1").toString(),
            query.value("documentType2").toString(),
            query.value("documentNumber2").toString(),
            query.value("expiryDate2").toString()
        ));
    }

    return vendors;
}

QVector<User> DatabaseManager::loadOtherUsers()
{
    QVector<User> users;
    QSqlQuery query(db);

    if (!query.exec("SELECT username, role FROM Users WHERE role != 'Vendor'")) {
        qDebug() << "Load users error:" << query.lastError().text();
        return users;
    }

    while (query.next()) {
        users.append(User(
            query.value("username").toString(),
            query.value("role").toString()
        ));
    }

    return users;
}

QVector<MarketDate> DatabaseManager::loadMarketDates()
{
    QVector<MarketDate> dates;
    QSqlQuery query(db);

    if (!query.exec("SELECT * FROM MarketSchedule ORDER BY marketDate ASC")) {
        qDebug() << "Load dates error:" << query.lastError().text();
        return dates;
    }

    while (query.next()) {
        dates.append(MarketDate(
            query.value("marketDate").toString(),
            query.value("foodBooked").toInt(),
            query.value("artisanBooked").toInt(),
            query.value("maxFood").toInt(),
            query.value("maxArtisan").toInt()
        ));
    }

    return dates;
}

QVector<Booking> DatabaseManager::loadBookings()
{
    QVector<Booking> list;
    QSqlQuery query(db);

    if (!query.exec("SELECT * FROM Bookings")) {
        qDebug() << "Load bookings error:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        list.append(Booking(
            query.value("vendorUsername").toString(),
            query.value("vendorCategory").toString(),
            query.value("marketDate").toString()
        ));
    }

    return list;
}

QVector<WaitlistEntry> DatabaseManager::loadWaitlistEntries()
{
    QVector<WaitlistEntry> list;
    QSqlQuery query(db);

    if (!query.exec("SELECT vendorUsername, vendorCategory, marketDate FROM Waitinglists ORDER BY id ASC")) {
        qDebug() << "Load waitlist error:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        list.append(WaitlistEntry(
            query.value("vendorUsername").toString(),
            query.value("vendorCategory").toString(),
            query.value("marketDate").toString()
        ));
    }

    return list;
}

QVector<Notification> DatabaseManager::loadNotifications()
{
    QVector<Notification> list;
    QSqlQuery query(db);

    if (!query.exec("SELECT vendorUsername, message FROM Notifications ORDER BY id ASC")) {
        qDebug() << "Load notifications error:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        list.append(Notification(
            query.value("vendorUsername").toString(),
            query.value("message").toString()
        ));
    }

    return list;
}

bool DatabaseManager::insertBooking(const Booking &booking)
{
    QSqlQuery query(db);
    query.prepare("INSERT INTO Bookings (vendorUsername, vendorCategory, marketDate) VALUES (?, ?, ?)");
    query.addBindValue(booking.getVendorUsername());
    query.addBindValue(booking.getVendorCategory());
    query.addBindValue(booking.getMarketDate());
    return query.exec();
}

bool DatabaseManager::deleteBooking(const QString &vendorUsername)
{
    QSqlQuery query(db);
    query.prepare("DELETE FROM Bookings WHERE vendorUsername = ?");
    query.addBindValue(vendorUsername);
    return query.exec();
}

bool DatabaseManager::insertWaitlistEntry(const WaitlistEntry &entry)
{
    QSqlQuery query(db);
    query.prepare("INSERT INTO Waitinglists (vendorUsername, vendorCategory, marketDate) VALUES (?, ?, ?)");
    query.addBindValue(entry.getVendorUsername());
    query.addBindValue(entry.getVendorCategory());
    query.addBindValue(entry.getMarketDate());
    return query.exec();
}

bool DatabaseManager::deleteWaitlistEntry(const QString &vendorUsername)
{
    QSqlQuery query(db);
    query.prepare("DELETE FROM Waitinglists WHERE vendorUsername = ?");
    query.addBindValue(vendorUsername);
    return query.exec();
}


bool DatabaseManager::deleteWaitlistEntryByVendorAndDate(const QString &vendorUsername, const QString &marketDate)
{
    QSqlQuery query(db);
    query.prepare("DELETE FROM Waitinglists WHERE vendorUsername = ? AND marketDate = ?");
    query.addBindValue(vendorUsername);
    query.addBindValue(marketDate);
    return query.exec();
}

bool DatabaseManager::insertNotification(const Notification &notification)
{
    QSqlQuery query(db);
    query.prepare("INSERT INTO Notifications (vendorUsername, message) VALUES (?, ?)");
    query.addBindValue(notification.getVendorUsername());
    query.addBindValue(notification.getMessage());
    return query.exec();
}

bool DatabaseManager::incrementBookedCount(const QString &marketDate, const QString &vendorCategory)
{
    QSqlQuery query(db);

    if (vendorCategory == "Food") {
        query.prepare("UPDATE MarketSchedule SET foodBooked = foodBooked + 1 WHERE marketDate = ?");
    } else {
        query.prepare("UPDATE MarketSchedule SET artisanBooked = artisanBooked + 1 WHERE marketDate = ?");
    }

    query.addBindValue(marketDate);
    return query.exec();
}

bool DatabaseManager::decrementBookedCount(const QString &marketDate, const QString &vendorCategory)
{
    QSqlQuery query(db);

    if (vendorCategory == "Food") {
        query.prepare("UPDATE MarketSchedule SET foodBooked = foodBooked - 1 WHERE marketDate = ?");
    } else {
        query.prepare("UPDATE MarketSchedule SET artisanBooked = artisanBooked - 1 WHERE marketDate = ?");
    }

    query.addBindValue(marketDate);
    return query.exec();
}