#pragma once

#include "TridiagonalSolver.h"

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Transient Heat Conduction (Backward Euler Implicit)
//
// Governing PDE:
//   dT/dt = alpha * d2T/dx2
//
// Thermal diffusivity:
//   alpha = k / (rho * cp)
//
// Discrete form at interior node i (time n+1):
//   -r*T_(i-1)^(n+1) + (1 + 2r)*T_i^(n+1) - r*T_(i+1)^(n+1) = T_i^n
//   r = alpha * dt / dx^2
//
// This leads to a tridiagonal linear system solved by Thomas algorithm.
// -----------------------------------------------------------------------------

struct ImplicitHeat1DConfig {
    double length = 0.1;
    double thermal_conductivity = 205.0;
    double density = 2700.0;
    double specific_heat = 900.0;
    double left_temperature = 373.15;
    double right_temperature = 293.15;
    double initial_temperature = 293.15;
    double time_step = 0.01;
    double final_time = 1.0;
    std::size_t node_count = 21;
};

class ImplicitHeat1DProblem {
public:
    explicit ImplicitHeat1DProblem(ImplicitHeat1DConfig config);

    void run();
    bool save_profile_csv(const std::string& file_path) const;

    const std::vector<double>& temperatures() const;
    double current_time() const;
    double node_spacing() const;
    double stability_ratio() const;

private:
    void validate_config() const;
    void initialize_temperature();
    void step_implicit();
    double alpha() const;

    ImplicitHeat1DConfig config_;
    std::vector<double> temperatures_;
    double current_time_ = 0.0;
    double node_spacing_ = 0.0;
    TridiagonalSolver solver_;
};
