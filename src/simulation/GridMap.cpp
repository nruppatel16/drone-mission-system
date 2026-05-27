#include "GridMap.h"
#include <iostream>
#include <iomanip>

static const std::string RESET  = "\033[0m";
static const std::string RED    = "\033[31m";
static const std::string GREEN  = "\033[32m";
static const std::string BLUE   = "\033[34m";
static const std::string YELLOW = "\033[33m";
static const std::string CYAN   = "\033[36m";

GridMap::GridMap(int rows, int cols) : rows(rows), cols(cols) {
    grid.assign(rows, std::vector<char>(cols, '.'));
    initObstacles();
}

void GridMap::initObstacles() {
    // Enemy border — last column
    for (int r = 0; r < rows; r++)
        grid[r][cols - 1] = '#';

    // Horizontal obstacle wall across the middle
    int mid = rows / 2;
    for (int c = 1; c < cols - 2; c++)
        grid[mid][c] = 'X';

    grid[0][0] = 'B';
    if (rows > 1 && cols > 5)
        grid[1][5] = 'C';
}

bool GridMap::isWalkable(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) return false;
    char cell = grid[row][col];
    return cell != 'X' && cell != '#';
}

void GridMap::clear() {
    grid.assign(rows, std::vector<char>(cols, '.'));
    pathSymbols.clear();
    pathTypes.clear();
    initObstacles();
}

void GridMap::setPathSymbol(Location loc, char symbol, DroneType type) {
    pathSymbols[loc] = symbol;
    pathTypes[loc]   = type;
}

void GridMap::setDrones(std::vector<std::shared_ptr<Drone>> d) {
    drones = std::move(d);
}

void GridMap::printMap() const {
    std::cout << "\n   ";
    for (int c = 0; c < cols; c++) std::cout << std::setw(2) << c;
    std::cout << "\n";

    for (int r = 0; r < rows; r++) {
        std::cout << std::setw(2) << r << " ";
        for (int c = 0; c < cols; c++) {
            Location loc(r, c);

            // Drone positions take priority
            bool hasDrone = false;
            for (const auto& drone : drones) {
                if (drone->getCurrentLocation() == loc) {
                    std::string color;
                    char sym;
                    switch (drone->getType()) {
                        case DroneType::RESCUE:       sym = 'R'; color = BLUE;   break;
                        case DroneType::COMBAT:       sym = 'C'; color = RED;    break;
                        case DroneType::SURVEILLANCE: sym = 'S'; color = GREEN;  break;
                        default:                      sym = 'D'; color = YELLOW; break;
                    }
                    std::cout << color << " " << sym << RESET;
                    hasDrone = true;
                    break;
                }
            }
            if (hasDrone) continue;

            // Path markings
            auto pit = pathSymbols.find(loc);
            if (pit != pathSymbols.end()) {
                std::string color;
                switch (pathTypes.at(loc)) {
                    case DroneType::RESCUE:       color = BLUE;  break;
                    case DroneType::COMBAT:       color = RED;   break;
                    case DroneType::SURVEILLANCE: color = GREEN; break;
                    default:                      color = CYAN;  break;
                }
                std::cout << color << " " << pit->second << RESET;
                continue;
            }

            // Static grid cell
            char cell = grid[r][c];
            if      (cell == 'B') std::cout << YELLOW << " B" << RESET;
            else if (cell == 'C') std::cout << CYAN   << " C" << RESET;
            else if (cell == 'X') std::cout << " X";
            else if (cell == '#') std::cout << " #";
            else                  std::cout << " .";
        }
        std::cout << "\n";
    }

    std::cout << "\nLegend: B=Base  C=Charger  X=Obstacle  #=Enemy Border\n"
              << "Drones: " << BLUE  << "R" << RESET << "=Rescue  "
                            << RED   << "C" << RESET << "=Combat  "
                            << GREEN << "S" << RESET << "=Surveillance\n"
              << "Paths:  " << BLUE  << "^" << RESET << "=Rescue  "
                            << RED   << "*" << RESET << "=Combat  "
                            << GREEN << "`" << RESET << "=Surveillance\n";
}
