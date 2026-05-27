#pragma once
#include <string>

enum class Role { COMMANDER, OPERATOR, GUEST };

class User {
    std::string username;
    std::string password;
    Role role;

public:
    User(std::string username, std::string password, Role role)
        : username(std::move(username)), password(std::move(password)), role(role) {}

    bool checkPassword(const std::string& pwd) const { return password == pwd; }
    const std::string& getUsername() const { return username; }
    Role getRole() const { return role; }

    std::string getRoleString() const {
        switch (role) {
            case Role::COMMANDER: return "COMMANDER";
            case Role::OPERATOR:  return "OPERATOR";
            case Role::GUEST:     return "GUEST";
            default:              return "UNKNOWN";
        }
    }
};
