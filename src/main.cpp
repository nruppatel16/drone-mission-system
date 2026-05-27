#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <string>
#include "security/AuthManager.h"
#include "security/User.h"
#include "drones/CombatDrone.h"
#include "drones/SurveillanceDrone.h"
#include "drones/RescueDrone.h"
#include "drones/BasicDrone.h"
#include "mission/MissionPlanner.h"
#include "mission/MissionQueue.h"
#include "mission/MissionLogger.h"
#include "simulation/Simulator.h"
#include "simulation/SimulatorConfig.h"

static MissionType parseMissionType(const std::string& s) {
    if (s == "COMBAT")       return MissionType::COMBAT;
    if (s == "SURVEILLANCE") return MissionType::SURVEILLANCE;
    return MissionType::RESCUE;
}

static void commanderMenu(std::vector<std::shared_ptr<Drone>>& pool,
                           MissionPlanner& planner, MissionQueue& queue) {
    int choice;
    do {
        std::cout << "\n=== COMMANDER MENU ===\n"
                  << "[1] Add Drone\n"
                  << "[2] Assign Mission\n"
                  << "[3] Run Simulation\n"
                  << "[4] View Mission Logs\n"
                  << "[5] Logout\n"
                  << "Choice: ";
        std::cin >> choice; std::cin.ignore();

        if (choice == 1) {
            std::string id, model, typeStr;
            std::cout << "Drone ID:    "; std::getline(std::cin, id);
            std::cout << "Model:       "; std::getline(std::cin, model);
            std::cout << "Type (COMBAT/SURVEILLANCE/RESCUE/BASIC): ";
            std::getline(std::cin, typeStr);

            Location base(0, 0);
            if (typeStr == "COMBAT") {
                int missiles;
                std::cout << "Missile count: "; std::cin >> missiles; std::cin.ignore();
                pool.push_back(std::make_shared<CombatDrone>(id, model, base, missiles));
            } else if (typeStr == "SURVEILLANCE") {
                pool.push_back(std::make_shared<SurveillanceDrone>(id, model, base));
            } else if (typeStr == "RESCUE") {
                pool.push_back(std::make_shared<RescueDrone>(id, model, base, true));
            } else {
                pool.push_back(std::make_shared<BasicDrone>(id, model, base));
            }
            std::cout << "Drone " << id << " added to fleet.\n";

        } else if (choice == 2) {
            std::string mid, typeStr;
            int row, col;
            std::cout << "Mission ID:   "; std::getline(std::cin, mid);
            std::cout << "Type (COMBAT/SURVEILLANCE/RESCUE): "; std::getline(std::cin, typeStr);
            std::cout << "Target row: "; std::cin >> row;
            std::cout << "Target col: "; std::cin >> col; std::cin.ignore();

            auto mission = planner.assignMission(mid, parseMissionType(typeStr), Location(row, col));
            if (mission) queue.addMission(mission);

        } else if (choice == 3) {
            if (queue.isEmpty()) {
                std::cout << "No missions queued.\n";
            } else {
                Simulator sim(queue, planner);
                sim.runSimulation();
                MissionLogger::printSummary();
            }

        } else if (choice == 4) {
            std::ifstream log("logs/mission_log.txt");
            if (log) {
                std::cout << "\n=== Mission Logs ===\n";
                std::string line;
                while (std::getline(log, line)) std::cout << line << "\n";
            } else {
                std::cout << "No logs found.\n";
            }
        }

    } while (choice != 5);
}

int main() {
    std::cout << "=== Autonomous Drone Command System (C++) ===\n\n";

    AuthManager auth;
    std::string username, password;
    std::cout << "Username: "; std::getline(std::cin, username);
    std::cout << "Password: "; std::getline(std::cin, password);

    const User* user = auth.login(username, password);
    if (!user) return 1;

    if (user->getRole() == Role::COMMANDER) {
        int rows = 10, cols = 10;
        std::cout << "Grid rows (default 10): "; std::cin >> rows;
        std::cout << "Grid cols (default 10): "; std::cin >> cols;
        std::cin.ignore();
        SimulatorConfig::setGridSize(rows, cols);
    }

    std::vector<std::shared_ptr<Drone>> dronePool;
    MissionPlanner planner(dronePool);
    MissionQueue queue;

    switch (user->getRole()) {
        case Role::COMMANDER:
            commanderMenu(dronePool, planner, queue);
            break;

        case Role::OPERATOR: {
            std::cout << "Running predefined operator missions...\n";
            SimulatorConfig::setGridSize(10, 10);
            dronePool.push_back(std::make_shared<SurveillanceDrone>("S-001", "Hawk", Location(0,0)));
            dronePool.push_back(std::make_shared<CombatDrone>("C-001", "Viper", Location(0,0), 5));
            auto m1 = planner.assignMission("OP-M1", MissionType::SURVEILLANCE, Location(3,4));
            auto m2 = planner.assignMission("OP-M2", MissionType::COMBAT,       Location(2,7));
            if (m1) queue.addMission(m1);
            if (m2) queue.addMission(m2);
            Simulator sim(queue, planner);
            sim.runSimulation();
            MissionLogger::printSummary();
            break;
        }

        case Role::GUEST: {
            std::ifstream log("logs/mission_log.txt");
            if (log) {
                std::cout << "\n=== Mission Logs (Read-Only) ===\n";
                std::string line;
                while (std::getline(log, line)) std::cout << line << "\n";
            } else {
                std::cout << "No logs available yet.\n";
            }
            break;
        }
    }

    return 0;
}
