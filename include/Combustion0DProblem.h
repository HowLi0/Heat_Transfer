#pragma once

#include <cstddef>
#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Formula Cheat Sheet: 0D Single-Step Combustion
//
// Reaction rate (Arrhenius law):
//   w = A * exp(-Ea / (R * T)) * Y
//
// Fuel consumption:
//   dY/dt = -w
//
// Temperature evolution:
//   dT/dt = (Q_release / cp) * w - cooling_rate * (T - T_ambient)
//
// This is a teaching model: it keeps the reaction/heat feedback but ignores flow,
// species transport, and detailed chemistry.
// -----------------------------------------------------------------------------

struct Combustion0DConfig {
    double time_step = 0.001;
    double final_time = 5.0;

    double initial_temperature = 650.0;
    double ambient_temperature = 300.0;
    double initial_fuel_mass_fraction = 1.0;

    double pre_exponential_factor = 3.0e7;      // 1/s
    double activation_energy = 90000.0;         // J/mol
    double gas_constant = 8.314462618;          // J/(mol*K)
    double specific_heat = 1000.0;              // J/(kg*K)
    double heat_release_per_mass_fuel = 2.5e6;   // J/kg
    double cooling_rate = 0.05;                 // 1/s
};

class Combustion0DProblem {
public:
    explicit Combustion0DProblem(Combustion0DConfig config);

    void run();
    bool save_history_csv(const std::string& file_path) const;

    const std::vector<double>& time_history() const;
    const std::vector<double>& temperature_history() const;
    const std::vector<double>& fuel_history() const;
    const std::vector<double>& reaction_rate_history() const;
    const std::vector<double>& temperature_rate_history() const;

    double final_temperature() const;
    double final_fuel_mass_fraction() const;
    double peak_temperature() const;

private:
    void validate_config() const;
    double reaction_rate(double temperature, double fuel_mass_fraction) const;

    Combustion0DConfig config_;
    std::vector<double> time_history_;
    std::vector<double> temperature_history_;
    std::vector<double> fuel_history_;
    std::vector<double> reaction_rate_history_;
    std::vector<double> temperature_rate_history_;
    double peak_temperature_ = 0.0;
};
