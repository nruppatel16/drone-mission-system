#pragma once
#include "Drone.h"

class SurveillanceDrone : public Drone {
public:
    SurveillanceDrone(std::string id, std::string model, Location loc);
    void performMission() override;
    std::string getTypeString() const override { return "SURVEILLANCE"; }
};
