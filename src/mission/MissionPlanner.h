#pragma once
#include <vector>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include "Mission.h"
#include "../drones/Drone.h"

class MissionPlanner {
    std::vector<std::shared_ptr<Drone>>& dronePool;
    std::unordered_set<std::string> assignedDrones;
    std::unordered_map<std::string, int> droneMissionCount;

public:
    explicit MissionPlanner(std::vector<std::shared_ptr<Drone>>& pool);

    std::shared_ptr<Mission> assignMission(
        const std::string& id, MissionType type, Location target);

    void resetAssignments();
    const std::vector<std::shared_ptr<Drone>>& getDronePool() const { return dronePool; }
};
