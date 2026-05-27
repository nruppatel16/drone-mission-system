#pragma once
#include <sqlite3.h>
#include <string>
#include "../drones/Drone.h"
#include "../utils/Location.h"

class ClearanceManager {
    sqlite3* db = nullptr;
    static const std::string DB_PATH;

public:
    ClearanceManager();
    ~ClearanceManager();

    bool hasClearance(const Drone& drone, Location target);

private:
    void initDatabase();
    void logDecision(const Drone& drone, Location loc, bool cleared);
};
