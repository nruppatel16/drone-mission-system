#pragma once
#include <vector>
#include <map>
#include <memory>
#include "../utils/Location.h"
#include "../drones/Drone.h"

class GridMap {
    int rows, cols;
    std::vector<std::vector<char>> grid;
    std::map<Location, char> pathSymbols;
    std::map<Location, DroneType> pathTypes;
    std::vector<std::shared_ptr<Drone>> drones;

public:
    GridMap(int rows, int cols);

    bool isWalkable(int row, int col) const;
    void clear();
    void setPathSymbol(Location loc, char symbol, DroneType type);
    void setDrones(std::vector<std::shared_ptr<Drone>> drones);
    void printMap() const;

    int getRows() const { return rows; }
    int getCols() const { return cols; }

private:
    void initObstacles();
};
