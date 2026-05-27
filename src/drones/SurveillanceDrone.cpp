#include "SurveillanceDrone.h"
#include <iostream>

SurveillanceDrone::SurveillanceDrone(std::string id, std::string model, Location loc)
    : Drone(std::move(id), std::move(model), loc, DroneType::SURVEILLANCE) {}

void SurveillanceDrone::performMission() {
    std::cout << "[SurveillanceDrone] " << id << " conducting reconnaissance at ("
              << currentLocation.row << "," << currentLocation.col << ")\n";
}
