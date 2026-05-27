#include "AuthManager.h"
#include <iostream>

AuthManager::AuthManager() {
    users.emplace("admin", User("admin", "1234", Role::COMMANDER));
    users.emplace("op1",   User("op1",   "pass", Role::OPERATOR));
    users.emplace("guest", User("guest", "0000", Role::GUEST));
}

const User* AuthManager::login(const std::string& username, const std::string& password) const {
    auto it = users.find(username);
    if (it != users.end() && it->second.checkPassword(password)) {
        std::cout << "Login successful. Role: " << it->second.getRoleString() << "\n";
        return &it->second;
    }
    std::cout << "Login failed.\n";
    return nullptr;
}
