#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY_H

#include <QString>

class WaitlistEntry
{
private:
    QString vendorUsername;
    QString vendorCategory;
    QString marketDate;

public:
    WaitlistEntry(const QString &vendorUsername = "",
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