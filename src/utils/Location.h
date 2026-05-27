#pragma once
#include <functional>

struct Location {
    int row, col;
    Location(int r = 0, int c = 0) : row(r), col(c) {}
    bool operator==(const Location& o) const { return row == o.row && col == o.col; }
    bool operator!=(const Location& o) const { return !(*this == o); }
    bool operator<(const Location& o) const {
        return row != o.row ? row < o.row : col < o.col;
    }
};

namespace std {
    template<>
    struct hash<Location> {
        size_t operator()(const Location& l) const {
            return hash<int>()(l.row) * 31 + hash<int>()(l.col);
        }
    };
}
