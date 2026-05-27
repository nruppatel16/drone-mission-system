#include "BasicDrone.h"
#include <iostream>

BasicDrone::BasicDrone(std::string id, std::string model, Location loc)
    : Drone(std::move(id), std::move(model), loc, DroneType::BASIC) {}

void BasicDrone::performMission() {
    std::cout << "[BasicDrone] " << id << " executing generic mission at ("
              << currentLocation.row << "," << currentLocation.col << ")\n";
}
