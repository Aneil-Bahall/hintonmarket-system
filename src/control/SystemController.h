#ifndef SYSTEMCONTROLLER_H
#define SYSTEMCONTROLLER_H

#include <QVector>
#include <QString>
#include <QStringList>

#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/MarketDate.h"
#include "../model/Booking.h"
#include "../model/WaitlistEntry.h"
#include "../model/Notification.h"
#include "DatabaseManager.h"

class SystemController
{
private:
    QVector<Vendor> vendors;
    QVector<User> otherUsers;
    QVector<MarketDate> marketDates;
    QVector<Booking> bookings;
    QVector<WaitlistEntry> waitlistEntries;
    QVector<Notification> notifications;

    DatabaseManager databaseManager;

    Vendor findVendor(const QString &vendorUsername) const
    {
        for (const Vendor &vendor : vendors) {
            if (vendor.getUsername() == vendorUsername) {
                return vendor;
            }
        }
        return Vendor();
    }

public:
    SystemController()
    {
        databaseManager.openDatabase();
        databaseManager.createTables();
        databaseManager.seedDefaultDataIfNeeded();
        reloadFromDatabase();
    }

    void reloadFromDatabase()
    {
        vendors = databaseManager.loadVendors();
        otherUsers = databaseManager.loadOtherUsers();
        marketDates = databaseManager.loadMarketDates();
        bookings = databaseManager.loadBookings();
        waitlistEntries = databaseManager.loadWaitlistEntries();
        notifications = databaseManager.loadNotifications();
    }

    QVector<Vendor> getVendors() const
    {
        return vendors;
    }

    QStringList getVendorUsernames() const
    {
        QStringList list;
        for (const Vendor &vendor : vendors) {
            list << vendor.getUsername();
        }
        return list;
    }

    QStringList getMarketDateStrings() const
    {
        QStringList list;
        for (const MarketDate &date : marketDates) {
            list << date.getDate();
        }
        return list;
    }

    QString getVendorCategory(const QString &vendorUsername) const
    {
        return findVendor(vendorUsername).getVendorCategory();
    }

    QVector<MarketDate>& getMarketDates()
    {
        return marketDates;
    }

    QVector<Booking>& getBookings()
    {
        return bookings;
    }

    QVector<WaitlistEntry>& getWaitlistEntries()
    {
        return waitlistEntries;
    }

    QVector<Notification>& getNotifications()
    {
        return notifications;
    }

    bool vendorHasBooking(const QString &vendorUsername) const
    {
        for (const Booking &booking : bookings) {
            if (booking.getVendorUsername() == vendorUsername) {
                return true;
            }
        }
        return false;
    }

    QString getVendorBookingDate(const QString &vendorUsername) const
    {
        for (const Booking &booking : bookings) {
            if (booking.getVendorUsername() == vendorUsername) {
                return booking.getMarketDate();
            }
        }
        return "None";
    }

    bool vendorIsWaitlisted(const QString &vendorUsername) const
    {
        for (const WaitlistEntry &entry : waitlistEntries) {
            if (entry.getVendorUsername() == vendorUsername) {
                return true;
            }
        }
        return false;
    }

    QString getVendorWaitlistDate(const QString &vendorUsername) const
    {
        for (const WaitlistEntry &entry : waitlistEntries) {
            if (entry.getVendorUsername() == vendorUsername) {
                return entry.getMarketDate();
            }
        }
        return "None";
    }

    int getVendorWaitlistPosition(const QString &vendorUsername) const
    {
        for (const WaitlistEntry &entry : waitlistEntries) {
            if (entry.getVendorUsername() == vendorUsername) {
                int position = 1;

                for (const WaitlistEntry &other : waitlistEntries) {
                    if (other.getMarketDate() == entry.getMarketDate() &&
                        other.getVendorCategory() == entry.getVendorCategory()) {
                        if (other.getVendorUsername() == vendorUsername) {
                            return position;
                        }
                        position++;
                    }
                }
            }
        }
        return -1;
    }

    QString getAllNotificationsForVendor(const QString &vendorUsername) const
    {
        QStringList vendorMessages;

        for (const Notification &notification : notifications) {
            if (notification.getVendorUsername() == vendorUsername) {
                vendorMessages.append("• " + notification.getMessage());
            }
        }

        if (vendorMessages.isEmpty()) {
            return "None";
        }

        return vendorMessages.join("\n");
    }

    void addNotification(const QString &vendorUsername, const QString &message)
    {
        Notification notification(vendorUsername, message);
        notifications.append(notification);
        databaseManager.insertNotification(notification);
    }

    bool isDateAvailable(const QString &marketDate, const QString &vendorCategory) const
    {
        for (const MarketDate &date : marketDates) {
            if (date.getDate() == marketDate) {
                if (vendorCategory == "Food") {
                    return date.getFoodAvailable() > 0;
                }
                if (vendorCategory == "Artisan") {
                    return date.getArtisanAvailable() > 0;
                }
            }
        }
        return false;
    }

    bool bookStall(const QString &vendorUsername,
                   const QString &vendorCategory,
                   const QString &marketDate)
    {
        if (vendorHasBooking(vendorUsername)) {
            return false;
        }

        for (int i = 0; i < marketDates.size(); ++i) {
            if (marketDates[i].getDate() == marketDate) {
                if (vendorCategory == "Food" && marketDates[i].getFoodAvailable() > 0) {
                    marketDates[i].incrementFoodBooked();

                    for (int waitIndex = 0; waitIndex < waitlistEntries.size(); ++waitIndex) {
                        if (waitlistEntries[waitIndex].getVendorUsername() == vendorUsername) {
                            databaseManager.deleteWaitlistEntryByVendorAndDate(
                                vendorUsername,
                                waitlistEntries[waitIndex].getMarketDate()
                            );
                            waitlistEntries.remove(waitIndex);
                            break;
                        }
                    }

                    Booking booking(vendorUsername, vendorCategory, marketDate);
                    bookings.append(booking);

                    databaseManager.incrementBookedCount(marketDate, vendorCategory);
                    databaseManager.insertBooking(booking);

                    addNotification(vendorUsername, "Booking confirmed for " + marketDate + ".");
                    return true;
                }

                if (vendorCategory == "Artisan" && marketDates[i].getArtisanAvailable() > 0) {
                    marketDates[i].incrementArtisanBooked();

                    for (int waitIndex = 0; waitIndex < waitlistEntries.size(); ++waitIndex) {
                        if (waitlistEntries[waitIndex].getVendorUsername() == vendorUsername) {
                            databaseManager.deleteWaitlistEntryByVendorAndDate(
                                vendorUsername,
                                waitlistEntries[waitIndex].getMarketDate()
                            );
                            waitlistEntries.remove(waitIndex);
                            break;
                        }
                    }

                    Booking booking(vendorUsername, vendorCategory, marketDate);
                    bookings.append(booking);

                    databaseManager.incrementBookedCount(marketDate, vendorCategory);
                    databaseManager.insertBooking(booking);

                    addNotification(vendorUsername, "Booking confirmed for " + marketDate + ".");
                    return true;
                }
            }
        }

        return false;
    }

    bool cancelBooking(const QString &vendorUsername)
    {
        for (int i = 0; i < bookings.size(); ++i) {
            if (bookings[i].getVendorUsername() == vendorUsername) {
                QString bookingDate = bookings[i].getMarketDate();
                QString vendorCategory = bookings[i].getVendorCategory();

                for (int j = 0; j < marketDates.size(); ++j) {
                    if (marketDates[j].getDate() == bookingDate) {
                        if (vendorCategory == "Food") {
                            marketDates[j].decrementFoodBooked();
                        } else if (vendorCategory == "Artisan") {
                            marketDates[j].decrementArtisanBooked();
                        }
                        break;
                    }
                }

                bookings.remove(i);

                databaseManager.decrementBookedCount(bookingDate, vendorCategory);
                databaseManager.deleteBooking(vendorUsername);

                addNotification(vendorUsername, "Booking cancelled for " + bookingDate + ".");

                for (const WaitlistEntry &entry : waitlistEntries) {
                    if (entry.getMarketDate() == bookingDate &&
                        entry.getVendorCategory() == vendorCategory) {
                        addNotification(entry.getVendorUsername(),
                                        "A stall is now available for " + bookingDate + ".");
                        break;
                    }
                }

                return true;
            }
        }

        return false;
    }

    bool joinWaitlist(const QString &vendorUsername,
                      const QString &vendorCategory,
                      const QString &marketDate)
    {
        if (vendorHasBooking(vendorUsername) || vendorIsWaitlisted(vendorUsername)) {
            return false;
        }

        if (isDateAvailable(marketDate, vendorCategory)) {
            return false;
        }

        WaitlistEntry entry(vendorUsername, vendorCategory, marketDate);
        waitlistEntries.append(entry);
        databaseManager.insertWaitlistEntry(entry);

        addNotification(vendorUsername, "Waitlist joined for " + marketDate + ".");
        return true;
    }

    bool cancelWaitlist(const QString &vendorUsername)
    {
        for (int i = 0; i < waitlistEntries.size(); ++i) {
            if (waitlistEntries[i].getVendorUsername() == vendorUsername) {
                QString date = waitlistEntries[i].getMarketDate();
                waitlistEntries.remove(i);

                databaseManager.deleteWaitlistEntry(vendorUsername);

                addNotification(vendorUsername, "Waitlist cancelled for " + date + ".");
                return true;
            }
        }
        return false;
    }

    bool bookStallForVendorByOperator(const QString &vendorUsername,
                                      const QString &marketDate,
                                      QString *errorMessage = nullptr)
    {
        const Vendor vendor = findVendor(vendorUsername);
        if (vendor.getUsername().isEmpty()) {
            if (errorMessage) *errorMessage = "Selected vendor was not found.";
            return false;
        }

        if (vendorHasBooking(vendorUsername)) {
            if (errorMessage) *errorMessage = "This vendor already has an active booking.";
            return false;
        }

        if (!bookStall(vendorUsername, vendor.getVendorCategory(), marketDate)) {
            if (errorMessage) *errorMessage = "No stall is available for that vendor category on the selected market date.";
            return false;
        }

        addNotification(vendorUsername,
                        "The market operator booked a stall for you for " + marketDate + ".");
        return true;
    }

    bool cancelVendorBookingByOperator(const QString &vendorUsername,
                                       QString *errorMessage = nullptr)
    {
        if (!vendorHasBooking(vendorUsername)) {
            if (errorMessage) *errorMessage = "This vendor does not currently have an active booking.";
            return false;
        }

        const QString bookingDate = getVendorBookingDate(vendorUsername);
        if (!cancelBooking(vendorUsername)) {
            if (errorMessage) *errorMessage = "Unable to cancel the vendor booking.";
            return false;
        }

        addNotification(vendorUsername,
                        "The market operator cancelled your booking for " + bookingDate + ".");
        return true;
    }

    bool removeVendorFromWaitlistByOperator(const QString &vendorUsername,
                                            const QString &marketDate,
                                            QString *errorMessage = nullptr)
    {
        for (int i = 0; i < waitlistEntries.size(); ++i) {
            if (waitlistEntries[i].getVendorUsername() == vendorUsername &&
                waitlistEntries[i].getMarketDate() == marketDate) {
                waitlistEntries.remove(i);
                databaseManager.deleteWaitlistEntryByVendorAndDate(vendorUsername, marketDate);
                addNotification(vendorUsername,
                                "The market operator removed you from the waitlist for " + marketDate + ".");
                return true;
            }
        }

        if (errorMessage) {
            *errorMessage = "That vendor is not on the waitlist for the selected market date.";
        }
        return false;
    }
};

#endif
