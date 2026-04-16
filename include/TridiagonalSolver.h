#pragma once

#include <vector>

// Thomas algorithm for tridiagonal linear systems.
// This is prepared for future implicit heat solvers.
class TridiagonalSolver {
public:
    // lower, diagonal, upper, rhs all have length n.
    // Convention: lower[0] and upper[n-1] are unused and can be zero.
    std::vector<double> solve(const std::vector<double>& lower,
                              const std::vector<double>& diagonal,
                              const std::vector<double>& upper,
                              const std::vector<double>& rhs) const;
};
