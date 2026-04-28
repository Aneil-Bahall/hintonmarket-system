#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <QString>

class Notification
{
private:
    QString vendorUsername;
    QString message;

public:
    Notification(const QString &vendorUsername = "",
                 const QString &message = "")
        : vendorUsername(vendorUsername),
          message(message) {}

    QString getVendorUsername() const
    {
        return vendorUsername;
    }

    QString getMessage() const
    {
        return message;
    }
};

#endif