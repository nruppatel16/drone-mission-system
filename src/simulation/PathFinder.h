#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "../utils/Location.h"

class GridMap;

class PathFinder {
    static std::unordered_map<std::string, std::vector<Location>> pathCache;

public:
    static std::vector<Location> findPath(const GridMap& grid, Location start, Location end);
    static void clearCache() { pathCache.clear(); }

private:
    static std::vector<Location> astar(const GridMap& grid, Location start, Location end);
    static int chebyshev(Location a, Location b);
    static std::vector<Location> reconstructPath(
        const std::unordered_map<Location, Location>& cameFrom, Location start, Location end);
};
