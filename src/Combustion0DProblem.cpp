#include "Combustion0DProblem.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <stdexcept>

Combustion0DProblem::Combustion0DProblem(Combustion0DConfig config)
    : config_(config) {
    validate_config();
}

void Combustion0DProblem::validate_config() const {
    if (config_.time_step <= 0.0) {
        throw std::invalid_argument("time_step must be positive");
    }
    if (config_.final_time <= 0.0) {
        throw std::invalid_argument("final_time must be positive");
    }
    if (config_.initial_temperature <= 0.0) {
        throw std::invalid_argument("initial_temperature must be positive");
    }
    if (config_.ambient_temperature <= 0.0) {
        throw std::invalid_argument("ambient_temperature must be positive");
    }
    if (config_.initial_fuel_mass_fraction < 0.0 || config_.initial_fuel_mass_fraction > 1.0) {
        throw std::invalid_argument("initial_fuel_mass_fraction must be between 0 and 1");
    }
    if (config_.pre_exponential_factor < 0.0) {
        throw std::invalid_argument("pre_exponential_factor must be non-negative");
    }
    if (config_.activation_energy <= 0.0) {
        throw std::invalid_argument("activation_energy must be positive");
    }
    if (config_.gas_constant <= 0.0) {
        throw std::invalid_argument("gas_constant must be positive");
    }
    if (config_.specific_heat <= 0.0) {
        throw std::invalid_argument("specific_heat must be positive");
    }
    if (config_.heat_release_per_mass_fuel < 0.0) {
        throw std::invalid_argument("heat_release_per_mass_fuel must be non-negative");
    }
    if (config_.cooling_rate < 0.0) {
        throw std::invalid_argument("cooling_rate must be non-negative");
    }
}

double Combustion0DProblem::reaction_rate(double temperature, double fuel_mass_fraction) const {
    if (fuel_mass_fraction <= 0.0) {
        return 0.0;
    }

    const double temperature_clamped = std::max(temperature, 1.0);
    const double arrhenius = config_.pre_exponential_factor * std::exp(-config_.activation_energy / (config_.gas_constant * temperature_clamped));
    return arrhenius * fuel_mass_fraction;
}

void Combustion0DProblem::run() {
    time_history_.clear();
    temperature_history_.clear();
    fuel_history_.clear();
    reaction_rate_history_.clear();
    temperature_rate_history_.clear();

    double current_time = 0.0;
    double temperature = config_.initial_temperature;
    double fuel_mass_fraction = config_.initial_fuel_mass_fraction;
    peak_temperature_ = temperature;

    const std::size_t steps = static_cast<std::size_t>(std::ceil(config_.final_time / config_.time_step));

    for (std::size_t step = 0; step <= steps; ++step) {
        const double w = reaction_rate(temperature, fuel_mass_fraction);
        const double temperature_rate = (config_.heat_release_per_mass_fuel / config_.specific_heat) * w - config_.cooling_rate * (temperature - config_.ambient_temperature);

        time_history_.push_back(current_time);
        temperature_history_.push_back(temperature);
        fuel_history_.push_back(fuel_mass_fraction);
        reaction_rate_history_.push_back(w);
        temperature_rate_history_.push_back(temperature_rate);
        peak_temperature_ = std::max(peak_temperature_, temperature);

        if (step == steps) {
            break;
        }

        const double next_temperature = temperature + config_.time_step * temperature_rate;
        const double next_fuel = std::max(0.0, fuel_mass_fraction - config_.time_step * w);

        temperature = next_temperature;
        fuel_mass_fraction = next_fuel;
        current_time += config_.time_step;
    }
}

bool Combustion0DProblem::save_history_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "time,temperature,fuel_mass_fraction,reaction_rate,temperature_rate,ambient_temperature,cooling_rate\n";
    for (std::size_t i = 0; i < time_history_.size(); ++i) {
        output << time_history_[i] << ','
               << temperature_history_[i] << ','
               << fuel_history_[i] << ','
               << reaction_rate_history_[i] << ','
               << temperature_rate_history_[i] << ','
               << config_.ambient_temperature << ','
               << config_.cooling_rate << '\n';
    }

    return true;
}

const std::vector<double>& Combustion0DProblem::time_history() const {
    return time_history_; 
}

const std::vector<double>& Combustion0DProblem::temperature_history() const {
    return temperature_history_;
}

const std::vector<double>& Combustion0DProblem::fuel_history() const {
    return fuel_history_;
}

const std::vector<double>& Combustion0DProblem::reaction_rate_history() const {
    return reaction_rate_history_;
}

const std::vector<double>& Combustion0DProblem::temperature_rate_history() const {
    return temperature_rate_history_;
}

double Combustion0DProblem::final_temperature() const {
    return temperature_history_.empty() ? config_.initial_temperature : temperature_history_.back();
}

double Combustion0DProblem::final_fuel_mass_fraction() const {
    return fuel_history_.empty() ? config_.initial_fuel_mass_fraction : fuel_history_.back();
}

double Combustion0DProblem::peak_temperature() const {
    return peak_temperature_;
}
