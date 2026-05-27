#pragma once
#include <vector>
#include <memory>
#include "../mission/MissionQueue.h"
#include "../mission/MissionPlanner.h"

class Simulator {
    MissionQueue& missionQueue;
    Location chargerLocation;
    double batteryDrainPerStep;

public:
    Simulator(MissionQueue& queue, MissionPlanner& planner);

    void runSimulation();

private:
    char pathCharFor(const std::shared_ptr<Drone>& drone) const;
    std::vector<std::shared_ptr<Mission>> fuelSort(
        std::vector<std::shared_ptr<Mission>> missions, Location start) const;
    void rechargeAll(const std::vector<std::shared_ptr<Drone>>& drones) const;
    int chebyshev(Location a, Location b) const;
};
