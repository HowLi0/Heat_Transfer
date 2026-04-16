#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 1D Multi-Layer Steady-State Conduction
//
// For each layer i:
//   R_i = L_i / (k_i * A)
//
// Total thermal resistance in series:
//   R_total = sum(R_i)
//
// Heat transfer rate:
//   Q = (T_left - T_right) / R_total
//
// Interface temperatures:
//   T_{m+1} = T_m - Q * R_m
//   where T_0 = T_left
//
// Inside each layer, temperature varies linearly:
//   T(x) = T_start + (x - x_start)/L_i * (T_end - T_start)
// -----------------------------------------------------------------------------

struct MultiLayerSection {
    // Layer thickness/length L_i (m).
    double length = 0.01;
    // Layer thermal conductivity k_i (W/(m*K)).
    double thermal_conductivity = 205.0;
};

struct MultiLayerSteadyStateConfig {
    // Cross-sectional area A (m^2).
    double area = 1.0;
    // Boundary temperatures (K).
    double left_temperature = 373.15;
    double right_temperature = 293.15;
    // Layers connected in series from left to right.
    std::vector<MultiLayerSection> layers;
    // Number of output nodes per layer, including the left endpoint.
    std::size_t nodes_per_layer = 11;
};

class MultiLayerSteadyStateProblem {
public:
    explicit MultiLayerSteadyStateProblem(MultiLayerSteadyStateConfig config);

    void solve();
    bool save_profile_csv(const std::string& file_path) const;

    const std::vector<double>& temperatures() const;
    const std::vector<double>& x_coordinates() const;
    const std::vector<double>& interface_temperatures() const;
    double heat_flux() const;
    double total_resistance() const;

private:
    void validate_config() const;
    void build_profile();

    MultiLayerSteadyStateConfig config_;
    std::vector<double> temperatures_;
    std::vector<double> x_coordinates_;
    std::vector<double> interface_temperatures_;
    std::vector<double> layer_resistances_;
    std::vector<std::size_t> layer_indices_;
    double heat_flux_ = 0.0;
    double total_resistance_ = 0.0;
};
