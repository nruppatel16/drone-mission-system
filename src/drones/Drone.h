#pragma once
#include <string>
#include <algorithm>
#include "../utils/Location.h"

enum class DroneType { BASIC, COMBAT, SURVEILLANCE, RESCUE };

class Drone {
protected:
    std::string id;
    std::string model;
    Location currentLocation;
    double batteryLevel;
    DroneType type;

public:
    Drone(std::string id, std::string model, Location loc, DroneType type);
    virtual ~Drone() = default;

    virtual void performMission() = 0;
    virtual std::string getTypeString() const = 0;

    const std::string& getId() const { return id; }
    const std::string& getModel() const { return model; }
    Location getCurrentLocation() const { return currentLocation; }
    double getBatteryLevel() const { return batteryLevel; }
    DroneType getType() const { return type; }

    void setCurrentLocation(Location loc) { currentLocation = loc; }
    void setBatteryLevel(double level) { batteryLevel = level; }
    void decreaseBattery(double amount) { batteryLevel = std::max(0.0, batteryLevel - amount); }
    void recharge() { batteryLevel = 100.0; }
};
