#pragma once

#include "UniformGrid2D.h"

#include <vector>

// Boundary module: prescribed temperatures on all four sides.
struct DirichletBoundary2D {
    double left = 373.15;
    double right = 293.15;
    double top = 293.15;
    double bottom = 293.15;

    void apply(std::vector<double>& temperatures, const UniformGrid2D& grid) const;
};
