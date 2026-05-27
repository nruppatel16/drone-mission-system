#include "Mission.h"
#include "../drones/Drone.h"
#include <iostream>

Mission::Mission(std::string id, MissionType type, std::shared_ptr<Drone> drone, Location target)
    : id(std::move(id)), type(type), assignedDrone(std::move(drone)),
      targetLocation(target), completed(false) {}

void Mission::startMission() {
    std::cout << "[Mission] Executing mission " << id << "\n";
    if (assignedDrone) assignedDrone->performMission();
    completed = true;
}
