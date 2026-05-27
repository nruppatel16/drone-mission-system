#pragma once
#include <memory>
#include "Mission.h"
#include "MissionLog.h"

class MissionLogger {
public:
    static void logMission(const std::shared_ptr<Mission>& mission, bool autoDeployed);
    static void logMissionWithStats(const std::shared_ptr<Mission>& mission, const MissionLog& log);
    static void printSummary();

private:
    static const std::string LOG_FILE;
    static int totalMissions;
    static int successCount;
    static int failCount;
    static double totalBatteryUsed;
    static int rechargeCount;
};
