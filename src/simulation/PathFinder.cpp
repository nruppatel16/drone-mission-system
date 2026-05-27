#include "PathFinder.h"
#include "GridMap.h"
#include <queue>
#include <algorithm>
#include <sstream>

std::unordered_map<std::string, std::vector<Location>> PathFinder::pathCache;

std::vector<Location> PathFinder::findPath(const GridMap& grid, Location start, Location end) {
    std::ostringstream key;
    key << start.row << "," << start.col << "->" << end.row << "," << end.col;
    auto it = pathCache.find(key.str());
    if (it != pathCache.end()) return it->second;

    auto path = astar(grid, start, end);
    pathCache[key.str()] = path;
    return path;
}

std::vector<Location> PathFinder::astar(const GridMap& grid, Location start, Location end) {
    const int rows = grid.getRows(), cols = grid.getCols();
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::unordered_map<Location, Location> cameFrom;
    std::unordered_map<Location, int> gScore;
    gScore[start] = 0;

    using Node = std::pair<int, Location>;
    auto cmp = [](const Node& a, const Node& b) { return a.first > b.first; };
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
    open.push({0, start});

    constexpr int dirs[8][2] = {
        {0,1},{1,0},{0,-1},{-1,0},
        {-1,-1},{-1,1},{1,-1},{1,1}
    };

    while (!open.empty()) {
        auto [cost, cur] = open.top(); open.pop();

        if (cur == end) return reconstructPath(cameFrom, start, end);
        if (visited[cur.row][cur.col]) continue;
        visited[cur.row][cur.col] = true;

        for (const auto& d : dirs) {
            int nr = cur.row + d[0], nc = cur.col + d[1];
            if (!grid.isWalkable(nr, nc)) continue;

            // Prevent diagonal corner-cutting
            if (d[0] != 0 && d[1] != 0) {
                if (!grid.isWalkable(cur.row + d[0], cur.col) ||
                    !grid.isWalkable(cur.row, cur.col + d[1])) continue;
            }

            Location nb(nr, nc);
            int tg = gScore[cur] + 1;
            if (!gScore.count(nb) || tg < gScore[nb]) {
                gScore[nb] = tg;
                cameFrom[nb] = cur;
                open.push({tg + chebyshev(nb, end), nb});
            }
        }
    }
    return {};
}

int PathFinder::chebyshev(Location a, Location b) {
    return std::max(std::abs(a.row - b.row), std::abs(a.col - b.col));
}

std::vector<Location> PathFinder::reconstructPath(
    const std::unordered_map<Location, Location>& cameFrom, Location start, Location end) {
    std::vector<Location> path;
    Location cur = end;
    while (cur != start) {
        path.push_back(cur);
        cur = cameFrom.at(cur);
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
