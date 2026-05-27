#include "RescueDrone.h"
#include <iostream>

RescueDrone::RescueDrone(std::string id, std::string model, Location loc, bool hasMedKit)
    : Drone(std::move(id), std::move(model), loc, DroneType::RESCUE), hasMedKit(hasMedKit) {}

void RescueDrone::performMission() {
    if (hasMedKit) {
        std::cout << "[RescueDrone] " << id << " delivering medical kit at ("
                  << currentLocation.row << "," << currentLocation.col << ")\n";
        hasMedKit = false;
    } else {
        std::cout << "[RescueDrone] " << id << " performing evacuation at ("
                  << currentLocation.row << "," << currentLocation.col << ")\n";
    }
}
