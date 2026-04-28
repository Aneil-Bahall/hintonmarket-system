#ifndef VENDOR_H
#define VENDOR_H

#include "User.h"
#include <QString>

class Vendor : public User
{
private:
    QString businessName;
    QString ownerName;
    QString email;
    QString phone;
    QString mailingAddress;
    QString vendorCategory;

    QString documentType1;
    QString documentNumber1;
    QString expiryDate1;

    QString documentType2;
    QString documentNumber2;
    QString expiryDate2;

public:
    Vendor(const QString &username = "",
           const QString &businessName = "",
           const QString &ownerName = "",
           const QString &email = "",
           const QString &phone = "",
           const QString &mailingAddress = "",
           const QString &vendorCategory = "",
           const QString &documentType1 = "",
           const QString &documentNumber1 = "",
           const QString &expiryDate1 = "",
           const QString &documentType2 = "",
           const QString &documentNumber2 = "",
           const QString &expiryDate2 = "")
        : User(username, "Vendor"),
          businessName(businessName),
          ownerName(ownerName),
          email(email),
          phone(phone),
          mailingAddress(mailingAddress),
          vendorCategory(vendorCategory),
          documentType1(documentType1),
          documentNumber1(documentNumber1),
          expiryDate1(expiryDate1),
          documentType2(documentType2),
          documentNumber2(documentNumber2),
          expiryDate2(expiryDate2) {}

    QString getBusinessName() const
    {
        return businessName;
    }

    QString getOwnerName() const
    {
        return ownerName;
    }

    QString getEmail() const
    {
        return email;
    }

    QString getPhone() const
    {
        return phone;
    }

    QString getMailingAddress() const
    {
        return mailingAddress;
    }

    QString getVendorCategory() const
    {
        return vendorCategory;
    }

    QString getDocumentType1() const
    {
        return documentType1;
    }

    QString getDocumentNumber1() const
    {
        return documentNumber1;
    }

    QString getExpiryDate1() const
    {
        return expiryDate1;
    }

    QString getDocumentType2() const
    {
        return documentType2;
    }

    QString getDocumentNumber2() const
    {
        return documentNumber2;
    }

    QString getExpiryDate2() const
    {
        return expiryDate2;
    }
};

#endif