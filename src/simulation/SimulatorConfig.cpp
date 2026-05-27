#include "SimulatorConfig.h"

namespace SimulatorConfig {
    int gridRows = 10;
    int gridCols = 10;

    void setGridSize(int rows, int cols) {
        gridRows = rows;
        gridCols = cols;
    }
}
