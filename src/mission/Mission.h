#pragma once
#include <string>
#include <memory>
#include "../utils/Location.h"
#include "MissionType.h"

class Drone;

class Mission {
    std::string id;
    MissionType type;
    std::shared_ptr<Drone> assignedDrone;
    Location targetLocation;
    bool completed;

public:
    Mission(std::string id, MissionType type, std::shared_ptr<Drone> drone, Location target);

    void startMission();

    const std::string& getId() const { return id; }
    MissionType getType() const { return type; }
    std::shared_ptr<Drone> getAssignedDrone() const { return assignedDrone; }
    Location getTargetLocation() const { return targetLocation; }
    bool isCompleted() const { return completed; }
};
