#pragma once
#include "Drone.h"

class RescueDrone : public Drone {
    bool hasMedKit;
public:
    RescueDrone(std::string id, std::string model, Location loc, bool hasMedKit);
    void performMission() override;
    std::string getTypeString() const override { return "RESCUE"; }
    bool hasMedicalKit() const { return hasMedKit; }
};
