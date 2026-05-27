#include "Simulator.h"
#include "GridMap.h"
#include "PathFinder.h"
#include "SimulatorConfig.h"
#include "../security/ClearanceManager.h"
#include "../mission/MissionLogger.h"
#include <iostream>
#include <map>
#include <algorithm>

Simulator::Simulator(MissionQueue& queue, MissionPlanner&)
    : missionQueue(queue), chargerLocation(1, 5) {
    int cells = SimulatorConfig::gridRows * SimulatorConfig::gridCols;
    batteryDrainPerStep = 3.0 + 0.1 * (cells / 100.0);
}

void Simulator::runSimulation() {
    std::cout << "\n=== Starting Simulation ===\n";

    // Group missions by drone
    std::map<std::string, std::vector<std::shared_ptr<Mission>>> groups;
    std::map<std::string, std::shared_ptr<Drone>> droneById;

    for (const auto& m : missionQueue.getAllMissions()) {
        const std::string& did = m->getAssignedDrone()->getId();
        groups[did].push_back(m);
        droneById[did] = m->getAssignedDrone();
    }

    std::cout << "Drones with missions: " << groups.size() << "\n";

    // Offer fuel-efficiency mode if any drone has multiple missions
    bool multi = false;
    for (const auto& [did, ms] : groups)
        if (ms.size() > 1) { multi = true; break; }

    int mode = 1;
    if (multi) {
        std::cout << "\n[1] Direct Orders   [2] Fuel Efficiency Mode\nChoice: ";
        std::cin >> mode; std::cin.ignore();
    }

    GridMap grid(SimulatorConfig::gridRows, SimulatorConfig::gridCols);
    grid.clear();

    for (auto& [did, drone] : droneById) {
        drone->setBatteryLevel(80.0);
        drone->setCurrentLocation(Location(0, 0));
    }

    std::map<Location, std::pair<char, DroneType>> allPaths;
    ClearanceManager cm;

    for (auto& [did, missions] : groups) {
        auto& drone = droneById[did];

        if (mode == 2 && missions.size() > 1)
            missions = fuelSort(missions, drone->getCurrentLocation());

        for (const auto& mission : missions) {
            Location start = drone->getCurrentLocation();
            Location end   = mission->getTargetLocation();

            if (!cm.hasClearance(*drone, end)) {
                std::cout << "Mission denied for " << drone->getId() << ": no clearance.\n";
                continue;
            }

            double totalNeeded = (chebyshev(start, end) + chebyshev(end, chargerLocation))
                                 * batteryDrainPerStep;

            if (drone->getBatteryLevel() < totalNeeded) {
                auto repath = PathFinder::findPath(grid, drone->getCurrentLocation(), chargerLocation);
                char pc = pathCharFor(drone);
                for (const auto& loc : repath) allPaths[loc] = {pc, drone->getType()};
                drone->decreaseBattery(repath.size() * batteryDrainPerStep);
                drone->setCurrentLocation(chargerLocation);
                drone->recharge();
            }

            auto mpath = PathFinder::findPath(grid, drone->getCurrentLocation(), end);
            char pc = pathCharFor(drone);
            for (const auto& loc : mpath) allPaths[loc] = {pc, drone->getType()};

            drone->setCurrentLocation(end);
            drone->decreaseBattery(mpath.size() * batteryDrainPerStep);
            mission->startMission();
            MissionLogger::logMission(mission, false);
        }
    }

    // Render
    for (const auto& [loc, st] : allPaths)
        grid.setPathSymbol(loc, st.first, st.second);

    std::vector<std::shared_ptr<Drone>> allDrones;
    for (const auto& [did, d] : droneById) allDrones.push_back(d);
    grid.setDrones(allDrones);

    std::cout << "\nGrid with Combined Paths:\n";
    grid.printMap();

    std::cout << "\nSimulation complete.\n";
    rechargeAll(allDrones);
}

char Simulator::pathCharFor(const std::shared_ptr<Drone>& drone) const {
    switch (drone->getType()) {
        case DroneType::RESCUE:       return '^';
        case DroneType::COMBAT:       return '*';
        case DroneType::SURVEILLANCE: return '`';
        default:                      return '+';
    }
}

std::vector<std::shared_ptr<Mission>> Simulator::fuelSort(
    std::vector<std::shared_ptr<Mission>> missions, Location start) const {
    std::vector<std::shared_ptr<Mission>> sorted;
    Location cur = start;
    while (!missions.empty()) {
        auto nearest = std::min_element(missions.begin(), missions.end(),
            [&](const auto& a, const auto& b) {
                return (std::abs(cur.row - a->getTargetLocation().row)
                      + std::abs(cur.col - a->getTargetLocation().col))
                     < (std::abs(cur.row - b->getTargetLocation().row)
                      + std::abs(cur.col - b->getTargetLocation().col));
            });
        cur = (*nearest)->getTargetLocation();
        sorted.push_back(*nearest);
        missions.erase(nearest);
    }
    return sorted;
}

void Simulator::rechargeAll(const std::vector<std::shared_ptr<Drone>>& drones) const {
    std::cout << "\nRecharging all drones...\n";
    for (const auto& d : drones) {
        d->recharge();
        std::cout << d->getId() << " -> 100%\n";
    }
}

int Simulator::chebyshev(Location a, Location b) const {
    return std::max(std::abs(a.row - b.row), std::abs(a.col - b.col));
}
