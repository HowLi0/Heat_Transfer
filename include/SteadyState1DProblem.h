#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Steady-State Conduction (No Internal Heat Source)
//
// Governing ODE:
//   d2T/dx2 = 0
//
// Analytic temperature profile:
//   T(x) = T_left + (x/L) * (T_right - T_left)
//
// Total heat transfer rate (named heat_flux in this project):
//   Q = k * A * (T_left - T_right) / L
//
// Thermal resistance:
//   R_th = L / (k * A)
//
// Equivalent form:
//   Q = DeltaT / R_th
// -----------------------------------------------------------------------------

struct SteadyState1DConfig {
    // Wall length/thickness L (m).
    double length = 0.1;
    // Cross-sectional area A (m^2).
    double area = 1.0;
    // Thermal conductivity k (W/(m*K)).
    double thermal_conductivity = 205.0;
    // Boundary temperatures (K).
    double left_temperature = 373.15;
    double right_temperature = 293.15;
    // Number of output nodes along x.
    std::size_t node_count = 21;
};

class SteadyState1DProblem {
public:
    explicit SteadyState1DProblem(SteadyState1DConfig config);

    // Build analytic linear steady profile T(x).
    void solve();
    // Export x, temperature, Q and R_th columns.
    bool save_profile_csv(const std::string& file_path) const;

    // Access profile T(x).
    const std::vector<double>& temperatures() const;
    // Return Q = k*A*(T_left - T_right)/L.
    double heat_flux() const;
    // Return R_th = L/(k*A).
    double thermal_resistance() const;
    // Return dx = L/(N-1).
    double node_spacing() const;

private:
    void validate_config() const;
    void build_linear_profile();

    SteadyState1DConfig config_;
    std::vector<double> temperatures_;
    double node_spacing_ = 0.0;
    double heat_flux_ = 0.0;
};
