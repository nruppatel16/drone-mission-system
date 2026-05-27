#include "MissionQueue.h"

void MissionQueue::addMission(std::shared_ptr<Mission> mission) {
    q.push(mission);
    allMissions.push_back(std::move(mission));
}

std::shared_ptr<Mission> MissionQueue::getNextMission() {
    if (q.empty()) return nullptr;
    auto m = q.front();
    q.pop();
    return m;
}
