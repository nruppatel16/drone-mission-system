#include "ClearanceManager.h"
#include <iostream>
#include <sstream>

const std::string ClearanceManager::DB_PATH = "clearance_logs.db";

ClearanceManager::ClearanceManager() {
    initDatabase();
}

ClearanceManager::~ClearanceManager() {
    if (db) sqlite3_close(db);
}

void ClearanceManager::initDatabase() {
    if (sqlite3_open(DB_PATH.c_str(), &db) != SQLITE_OK) {
        std::cerr << "DB open error: " << sqlite3_errmsg(db) << "\n";
        db = nullptr;
        return;
    }
    const char* sql =
        "CREATE TABLE IF NOT EXISTS ClearanceLogs ("
        "id        INTEGER PRIMARY KEY AUTOINCREMENT,"
        "droneId   TEXT    NOT NULL,"
        "droneType TEXT    NOT NULL,"
        "location  TEXT    NOT NULL,"
        "cleared   INTEGER NOT NULL,"
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP);";

    char* err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::cerr << "DB init error: " << err << "\n";
        sqlite3_free(err);
    }
}

bool ClearanceManager::hasClearance(const Drone& drone, Location target) {
    bool cleared = (drone.getType() == DroneType::COMBAT ||
                    drone.getType() == DroneType::SURVEILLANCE);
    logDecision(drone, target, cleared);
    return cleared;
}

void ClearanceManager::logDecision(const Drone& drone, Location loc, bool cleared) {
    if (!db) return;

    std::ostringstream locStr;
    locStr << "(" << loc.row << "," << loc.col << ")";

    std::string typeStr;
    switch (drone.getType()) {
        case DroneType::COMBAT:       typeStr = "COMBAT";       break;
        case DroneType::SURVEILLANCE: typeStr = "SURVEILLANCE"; break;
        case DroneType::RESCUE:       typeStr = "RESCUE";       break;
        default:                      typeStr = "BASIC";        break;
    }

    const char* sql =
        "INSERT INTO ClearanceLogs (droneId, droneType, location, cleared) VALUES (?,?,?,?)";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return;

    sqlite3_bind_text(stmt, 1, drone.getId().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, typeStr.c_str(),          -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, locStr.str().c_str(),     -1, SQLITE_TRANSIENT);
    sqlite3_bind_int (stmt, 4, cleared ? 1 : 0);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}
