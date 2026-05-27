#pragma once
#include "Drone.h"

class BasicDrone : public Drone {
public:
    BasicDrone(std::string id, std::string model, Location loc);
    void performMission() override;
    std::string getTypeString() const override { return "BASIC"; }
};
