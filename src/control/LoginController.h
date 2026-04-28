#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <QVector>
#include "../model/Vendor.h"
#include "../model/User.h"
#include "DatabaseManager.h"

class LoginController
{
private:
    QVector<Vendor> vendors;
    QVector<User> otherUsers;

    DatabaseManager databaseManager;

public:
    LoginController()
    {
        databaseManager.openDatabase();
        databaseManager.createTables();
        databaseManager.seedDefaultDataIfNeeded();

        vendors = databaseManager.loadVendors();
        otherUsers = databaseManager.loadOtherUsers();
    }

    bool isValidUser(const QString &username) const
    {
        for (const Vendor &vendor : vendors) {
            if (vendor.getUsername() == username) {
                return true;
            }
        }

        for (const User &user : otherUsers) {
            if (user.getUsername() == username) {
                return true;
            }
        }

        return false;
    }

    bool isVendor(const QString &username) const
    {
        for (const Vendor &vendor : vendors) {
            if (vendor.getUsername() == username) {
                return true;
            }
        }
        return false;
    }

    Vendor getVendorByUsername(const QString &username) const
    {
        for (const Vendor &vendor : vendors) {
            if (vendor.getUsername() == username) {
                return vendor;
            }
        }
        return Vendor();
    }

    User getOtherUserByUsername(const QString &username) const
    {
        for (const User &user : otherUsers) {
            if (user.getUsername() == username) {
                return user;
            }
        }
        return User("", "");
    }

    QVector<Vendor> getAllVendors() const
    {
        return vendors;
    }

    QVector<User> getAllOtherUsers() const
    {
        return otherUsers;
    }
};

#endif