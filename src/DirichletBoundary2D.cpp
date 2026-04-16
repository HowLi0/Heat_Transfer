#include "DirichletBoundary2D.h"

void DirichletBoundary2D::apply(std::vector<double>& temperatures, const UniformGrid2D& grid) const {
    for (std::size_t j = 0; j < grid.ny(); ++j) {
        temperatures[grid.index(0, j)] = left;
        temperatures[grid.index(grid.nx() - 1, j)] = right;
    }

    for (std::size_t i = 0; i < grid.nx(); ++i) {
        temperatures[grid.index(i, 0)] = bottom;
        temperatures[grid.index(i, grid.ny() - 1)] = top;
    }
}
