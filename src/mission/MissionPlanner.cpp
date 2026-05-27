#include "MissionPlanner.h"
#include "MissionLogger.h"
#include "MissionLog.h"
#include "../drones/CombatDrone.h"
#include "../drones/SurveillanceDrone.h"
#include "../drones/RescueDrone.h"
#include "../simulation/GridMap.h"
#include "../simulation/PathFinder.h"
#include "../simulation/SimulatorConfig.h"
#include <iostream>
#include <chrono>
#include <climits>

MissionPlanner::MissionPlanner(std::vector<std::shared_ptr<Drone>>& pool) : dronePool(pool) {}

std::shared_ptr<Mission> MissionPlanner::assignMission(
    const std::string& id, MissionType type, Location target) {

    std::shared_ptr<Drone> best = nullptr;
    int minDist = INT_MAX;

    for (const auto& drone : dronePool) {
        const std::string& did = drone->getId();
        bool assigned = assignedDrones.count(did) > 0;

        bool typeMatch = (type == MissionType::COMBAT      && drone->getType() == DroneType::COMBAT)      ||
                         (type == MissionType::SURVEILLANCE && drone->getType() == DroneType::SURVEILLANCE)||
                         (type == MissionType::RESCUE       && drone->getType() == DroneType::RESCUE);

        int count = droneMissionCount.count(did) ? droneMissionCount.at(did) : 0;
        if (assigned && (!typeMatch || count >= 3)) continue;

        int dist = std::abs(drone->getCurrentLocation().row - target.row)
                 + std::abs(drone->getCurrentLocation().col - target.col);
        if (dist < minDist) { best = drone; minDist = dist; }
    }

    bool autoDeployed = false;
    if (!best) {
        auto ts = std::chrono::system_clock::now().time_since_epoch().count();
        std::string did = "AUTO-" + std::to_string(ts);
        Location base(0, 0);
        switch (type) {
            case MissionType::COMBAT: {
                int missiles = 3;
                std::cout << "No combat drone available. Enter missile count: ";
                std::cin >> missiles; std::cin.ignore();
                best = std::make_shared<CombatDrone>(did, "AutoGen", base, missiles);
                break;
            }
            case MissionType::SURVEILLANCE:
                best = std::make_shared<SurveillanceDrone>(did, "AutoGen", base);
                break;
            case MissionType::RESCUE:
                best = std::make_shared<RescueDrone>(did, "AutoGen", base, true);
                break;
        }
        dronePool.push_back(best);
        std::cout << "No suitable drone — auto-deployed: " << did << "\n";
        autoDeployed = true;
    }

    assignedDrones.insert(best->getId());

    GridMap grid(SimulatorConfig::gridRows, SimulatorConfig::gridCols);
    Location start = best->getCurrentLocation();
    const Location charger(1, 5);

    auto toTarget  = PathFinder::findPath(grid, start, target);
    auto toCharger = PathFinder::findPath(grid, target, charger);
    double battNeeded = (toTarget.size() + toCharger.size()) * 5.0;

    if (best->getBatteryLevel() < battNeeded) {
        std::cout << "Low battery — rerouting to charger first...\n";
        auto toChNow = PathFinder::findPath(grid, start, charger);
        if (!toChNow.empty()) {
            best->decreaseBattery(toChNow.size() * 5.0);
            best->setCurrentLocation(charger);
            best->recharge();
            std::cout << "Recharged to 100% before mission.\n";
        } else {
            std::cout << "No path to charger. Mission cannot be assigned.\n";
            return nullptr;
        }
    }

    int eta = static_cast<int>(toTarget.size());
    std::cout << "Mission " << id << " -> Drone " << best->getId()
              << " | Path: " << eta << " steps | Battery after: "
              << (best->getBatteryLevel() - eta * 5.0) << "%\n";

    best->decreaseBattery(eta * 5.0);
    droneMissionCount[best->getId()]++;

    auto mission = std::make_shared<Mission>(id, type, best, target);
    MissionLogger::logMission(mission, autoDeployed);

    MissionLog log(id, start, target, eta, eta * 5.0,
                   best->getBatteryLevel() == 100.0, eta > 0);
    MissionLogger::logMissionWithStats(mission, log);

    return mission;
}

void MissionPlanner::resetAssignments() {
    assignedDrones.clear();
    droneMissionCount.clear();
}
