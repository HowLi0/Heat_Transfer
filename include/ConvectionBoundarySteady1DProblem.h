#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Steady Conduction + Convection/Radiation Boundary
//
// Left boundary: fixed temperature T_left.
// Right boundary: convection to ambient air and optional simplified radiation.
//
// Resistances in series:
//   R_cond = L / (k*A)
//   h_rad = 4 * epsilon * sigma * T_ref^3    (linearized radiation)
//   h_total = h_conv + h_rad
//   T_eff = (h_conv*T_air + h_rad*T_sur) / h_total
//   R_boundary = 1 / (h_total*A)
//   R_total = R_cond + R_boundary
//
// Heat transfer rate:
//   Q = (T_left - T_eff) / R_total
//
// Surface temperature at x=L:
//   T_surface = T_eff + Q * R_boundary
// -----------------------------------------------------------------------------

struct ConvectionBoundarySteady1DConfig {
    double length = 0.02;
    double area = 1.0;
    double thermal_conductivity = 205.0;
    double left_temperature = 373.15;
    double ambient_temperature = 293.15;
    double surroundings_temperature = 293.15;
    double convection_coefficient = 20.0;
    bool enable_radiation = false;
    double emissivity = 0.8;
    double stefan_boltzmann = 5.670374419e-8;
    double radiation_linearization_temperature = 0.0;
    std::size_t node_count = 41;
};

class ConvectionBoundarySteady1DProblem {
public:
    explicit ConvectionBoundarySteady1DProblem(ConvectionBoundarySteady1DConfig config);

    void solve();
    bool save_profile_csv(const std::string& file_path) const;

    const std::vector<double>& temperatures() const;
    double heat_flux() const;
    double total_resistance() const;
    double surface_temperature() const;
    double radiation_coefficient() const;
    double total_boundary_coefficient() const;
    double effective_ambient_temperature() const;
    double node_spacing() const;

private:
    void validate_config() const;
    void build_profile();

    ConvectionBoundarySteady1DConfig config_;
    std::vector<double> temperatures_;
    double node_spacing_ = 0.0;
    double heat_flux_ = 0.0;
    double total_resistance_ = 0.0;
    double surface_temperature_ = 0.0;
    double radiation_coefficient_ = 0.0;
    double total_boundary_coefficient_ = 0.0;
    double effective_ambient_temperature_ = 0.0;
};
