#pragma once
#include <string>
#include "../utils/Location.h"

struct MissionLog {
    std::string missionId;
    Location start;
    Location target;
    int pathLength;
    double batteryUsed;
    bool recharged;
    bool success;

    MissionLog(std::string id, Location start, Location target,
               int pathLen, double battUsed, bool recharged, bool success)
        : missionId(std::move(id)), start(start), target(target),
          pathLength(pathLen), batteryUsed(battUsed), recharged(recharged), success(success) {}
};
