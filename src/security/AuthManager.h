#pragma once
#include <map>
#include <string>
#include "User.h"

class AuthManager {
    std::map<std::string, User> users;

public:
    AuthManager();
    const User* login(const std::string& username, const std::string& password) const;
};
