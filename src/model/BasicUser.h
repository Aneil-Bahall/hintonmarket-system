#ifndef BASICUSER_H
#define BASICUSER_H

#include "User.h"
#include <QString>

class BasicUser : public User
{
public:
    BasicUser(const QString &username = "",
              const QString &role = "")
        : User(username, role) {}
};

#endif