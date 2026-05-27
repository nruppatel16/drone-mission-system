#include "Drone.h"

Drone::Drone(std::string id, std::string model, Location loc, DroneType type)
    : id(std::move(id)), model(std::move(model)), currentLocation(loc),
      batteryLevel(100.0), type(type) {}
