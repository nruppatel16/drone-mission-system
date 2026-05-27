#include "MissionLogger.h"
#include "../drones/Drone.h"
#include <fstream>
#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <sys/stat.h>

const std::string MissionLogger::LOG_FILE = "logs/mission_log.txt";
int MissionLogger::totalMissions = 0;
int MissionLogger::successCount = 0;
int MissionLogger::failCount = 0;
double MissionLogger::totalBatteryUsed = 0.0;
int MissionLogger::rechargeCount = 0;

static std::string getTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

static std::string missionTypeStr(MissionType type) {
    switch (type) {
        case MissionType::COMBAT:       return "COMBAT";
        case MissionType::SURVEILLANCE: return "SURVEILLANCE";
        case MissionType::RESCUE:       return "RESCUE";
        default:                        return "UNKNOWN";
    }
}

void MissionLogger::logMission(const std::shared_ptr<Mission>& mission, bool autoDeployed) {
    mkdir("logs", 0755);
    std::ofstream out(LOG_FILE, std::ios::app);
    if (!out) return;

    out << "[" << getTimestamp() << "] Mission " << mission->getId()
        << " | Type: "        << missionTypeStr(mission->getType())
        << " | Drone: "       << mission->getAssignedDrone()->getId()
        << " | AutoDeployed: "<< (autoDeployed ? "YES" : "NO")
        << " | Target: ("     << mission->getTargetLocation().row
        << ","                << mission->getTargetLocation().col << ")\n";
}

void MissionLogger::logMissionWithStats(const std::shared_ptr<Mission>& mission, const MissionLog& log) {
    mkdir("logs", 0755);
    std::ofstream out(LOG_FILE, std::ios::app);
    if (!out) return;

    totalMissions++;
    totalBatteryUsed += log.batteryUsed;
    if (log.recharged) rechargeCount++;
    if (log.success) successCount++; else failCount++;

    out << "  -> PathLength: " << log.pathLength
        << " | BatteryUsed: " << log.batteryUsed
        << "% | Recharged: "  << (log.recharged ? "YES" : "NO")
        << " | Success: "     << (log.success ? "YES" : "NO") << "\n";
}

void MissionLogger::printSummary() {
    std::cout << "\n=== Mission Summary ===\n"
              << "Total: "             << totalMissions
              << " | Success: "        << successCount
              << " | Failed: "         << failCount       << "\n"
              << "Total Battery Used: "<< totalBatteryUsed
              << "% | Recharges: "     << rechargeCount   << "\n";
}
