#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Transient Heat Conduction (Explicit FDM)
//
// Governing PDE:
//   dT/dt = alpha * d2T/dx2
//
// Thermal diffusivity:
//   alpha = k / (rho * cp)
//
// Uniform grid and time step:
//   dx = L / (N - 1)
//   dt = time_step
//
// Explicit update at interior node i:
//   T_i^(n+1) = T_i^n + r * (T_(i+1)^n - 2*T_i^n + T_(i-1)^n)
//   r = alpha * dt / dx^2
//
// Stability condition (1D explicit diffusion):
//   r <= 0.5
//
// Boundary condition used here (Dirichlet):
//   T(0, t) = T_left, T(L, t) = T_right
// -----------------------------------------------------------------------------

// All physical and numerical inputs for the 1D transient heat problem.
struct Heat1DConfig {
    // Geometry: total plate/rod length in meters.
    double length = 0.1;
    // Material properties.
    double thermal_conductivity = 205.0;
    double density = 2700.0;
    double specific_heat = 900.0;
    // Dirichlet boundary temperatures (Kelvin).
    double left_temperature = 373.15;
    double right_temperature = 293.15;
    // Initial condition and time marching controls.
    double initial_temperature = 293.15;
    double time_step = 0.01;
    double final_time = 1.0;
    // Number of spatial nodes, including boundaries.
    std::size_t node_count = 21;
};

// Solves 1D transient heat conduction using explicit finite differences.
class Heat1DProblem {
public:
    explicit Heat1DProblem(Heat1DConfig config);

    // Time-march from t=0 to final_time using explicit update formula.
    void run();
    // Export x and T(x, final_time).
    bool save_profile_csv(const std::string& file_path) const;

    // Access final temperature field T_i.
    const std::vector<double>& temperatures() const;
    // Current simulation time t.
    double current_time() const;
    // Spatial step dx = L/(N-1).
    double node_spacing() const;

private:
    // Basic input safety checks.
    void validate_config() const;
    // Set initial field and boundary nodes.
    void initialize_temperature();
    // Apply one step of:
    // T_i^(n+1) = T_i^n + r*(T_(i+1)^n - 2*T_i^n + T_(i-1)^n).
    void step_explicit();
    // Thermal diffusivity alpha = k/(rho*cp).
    double alpha() const;

    Heat1DConfig config_;
    std::vector<double> temperatures_;
    double current_time_ = 0.0;
    double node_spacing_ = 0.0;
};
