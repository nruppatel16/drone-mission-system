#include "CombatDrone.h"
#include <iostream>

CombatDrone::CombatDrone(std::string id, std::string model, Location loc, int missiles)
    : Drone(std::move(id), std::move(model), loc, DroneType::COMBAT), missileCount(missiles) {}

void CombatDrone::performMission() {
    if (missileCount > 0) {
        std::cout << "[CombatDrone] " << id << " engaging target at ("
                  << currentLocation.row << "," << currentLocation.col
                  << ") — missiles remaining: " << --missileCount << "\n";
    } else {
        std::cout << "[CombatDrone] " << id << " out of missiles. Requesting reload.\n";
    }
}
