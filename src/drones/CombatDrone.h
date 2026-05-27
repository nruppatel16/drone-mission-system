#pragma once
#include "Drone.h"

class CombatDrone : public Drone {
    int missileCount;
public:
    CombatDrone(std::string id, std::string model, Location loc, int missiles);
    void performMission() override;
    std::string getTypeString() const override { return "COMBAT"; }
    int getMissileCount() const { return missileCount; }
    void reload(int count) { missileCount += count; }
};
