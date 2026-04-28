#ifndef BOOKING_H
#define BOOKING_H

#include <QString>

class Booking
{
private:
    QString vendorUsername;
    QString vendorCategory;
    QString marketDate;

public:
    Booking(const QString &vendorUsername = "",
            const QString &vendorCategory = "",
            const QString &marketDate = "")
        : vendorUsername(vendorUsername),
          vendorCategory(vendorCategory),
          marketDate(marketDate) {}

    QString getVendorUsername() const
    {
        return vendorUsername;
    }

    QString getVendorCategory() const
    {
        return vendorCategory;
    }

    QString getMarketDate() const
    {
        return marketDate;
    }
};

#endif