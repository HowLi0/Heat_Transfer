#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Steady Advection-Diffusion
//
// Governing ODE:
//   alpha * d2T/dx2 - u * dT/dx = 0
//
// alpha: thermal diffusivity (m^2/s)
// u: flow velocity along +x (m/s)
//
// Discretization:
//   diffusion term: central difference
//   advection term: first-order upwind
//
// The resulting linear system is tridiagonal and solved with Thomas algorithm.
// -----------------------------------------------------------------------------

struct AdvectionDiffusion1DConfig {
    double length = 0.1;
    std::size_t node_count = 101;

    // Thermal diffusivity alpha = k/(rho*cp).
    double diffusivity = 1.0e-4;
    // Positive means flow from left to right.
    double velocity = 0.0;

    double left_temperature = 373.15;
    double right_temperature = 293.15;
};

class AdvectionDiffusion1DProblem {
public:
    explicit AdvectionDiffusion1DProblem(AdvectionDiffusion1DConfig config);

    void solve();
    bool save_profile_csv(const std::string& file_path) const;

    const std::vector<double>& temperatures() const;
    double temperature(std::size_t i) const;

    std::size_t node_count() const;
    double node_spacing() const;
    double velocity() const;
    double diffusivity() const;
    double peclet_number_cell() const;
    double peclet_number_domain() const;

private:
    void validate_config() const;
    double x(std::size_t i) const;

    AdvectionDiffusion1DConfig config_;
    std::vector<double> temperatures_;
    double dx_ = 0.0;
};
