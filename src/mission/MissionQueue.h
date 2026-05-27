#pragma once
#include <queue>
#include <vector>
#include <memory>
#include "Mission.h"

class MissionQueue {
    std::queue<std::shared_ptr<Mission>> q;
    std::vector<std::shared_ptr<Mission>> allMissions;

public:
    void addMission(std::shared_ptr<Mission> mission);
    std::shared_ptr<Mission> getNextMission();
    bool isEmpty() const { return q.empty(); }
    int size() const { return static_cast<int>(q.size()); }
    const std::vector<std::shared_ptr<Mission>>& getAllMissions() const { return allMissions; }
};
