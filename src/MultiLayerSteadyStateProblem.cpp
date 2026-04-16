#include "MultiLayerSteadyStateProblem.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

// -----------------------------------------------------------------------------
// 1D Multi-Layer Steady-State Conduction
//
// Resistance network form:
//   R_i = L_i / (k_i * A)
//   R_total = sum(R_i)
//   Q = (T_left - T_right) / R_total
//
// Interface temperatures are computed cumulatively:
//   T_{i+1} = T_i - Q * R_i
//
// Each layer is then expanded into a linear profile for CSV output.
// -----------------------------------------------------------------------------

MultiLayerSteadyStateProblem::MultiLayerSteadyStateProblem(MultiLayerSteadyStateConfig config)
    : config_(config) {
    validate_config();
}

void MultiLayerSteadyStateProblem::validate_config() const {
    if (config_.area <= 0.0) {
        throw std::invalid_argument("area must be positive");
    }
    if (config_.layers.empty()) {
        throw std::invalid_argument("at least one layer is required");
    }
    if (config_.nodes_per_layer < 2) {
        throw std::invalid_argument("nodes_per_layer must be at least 2");
    }

    for (const auto& layer : config_.layers) {
        if (layer.length <= 0.0) {
            throw std::invalid_argument("each layer length must be positive");
        }
        if (layer.thermal_conductivity <= 0.0) {
            throw std::invalid_argument("each layer thermal_conductivity must be positive");
        }
    }
}

void MultiLayerSteadyStateProblem::build_profile() {
    layer_resistances_.assign(config_.layers.size(), 0.0);
    total_resistance_ = 0.0;

    for (std::size_t i = 0; i < config_.layers.size(); ++i) {
        const auto& layer = config_.layers[i];
        // Formula: R_i = L_i / (k_i * A)
        layer_resistances_[i] = layer.length / (layer.thermal_conductivity * config_.area);
        total_resistance_ += layer_resistances_[i];
    }

    // Formula: Q = (T_left - T_right) / R_total
    heat_flux_ = (config_.left_temperature - config_.right_temperature) / total_resistance_;

    // Formula: T_{i+1} = T_i - Q * R_i
    interface_temperatures_.assign(config_.layers.size() + 1, 0.0);
    interface_temperatures_.front() = config_.left_temperature;
    for (std::size_t i = 0; i < config_.layers.size(); ++i) {
        interface_temperatures_[i + 1] = interface_temperatures_[i] - heat_flux_ * layer_resistances_[i];
    }

    temperatures_.clear();
    x_coordinates_.clear();
    layer_indices_.clear();

    double x_cursor = 0.0;
    for (std::size_t i = 0; i < config_.layers.size(); ++i) {
        const auto& layer = config_.layers[i];
        const double start_temperature = interface_temperatures_[i];
        const double end_temperature = interface_temperatures_[i + 1];

        for (std::size_t node = 0; node < config_.nodes_per_layer; ++node) {
            if (i > 0 && node == 0) {
                continue;
            }

            const double fraction = static_cast<double>(node) / static_cast<double>(config_.nodes_per_layer - 1);
            const double x_local = fraction * layer.length;
            const double temperature = start_temperature + fraction * (end_temperature - start_temperature);

            x_coordinates_.push_back(x_cursor + x_local);
            temperatures_.push_back(temperature);
            layer_indices_.push_back(i);
        }

        x_cursor += layer.length;
    }
}

void MultiLayerSteadyStateProblem::solve() {
    build_profile();
}

bool MultiLayerSteadyStateProblem::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,heat_flux,total_resistance,layer_index\n";
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        output << x_coordinates_[i] << ','
               << temperatures_[i] << ','
               << heat_flux_ << ','
               << total_resistance_ << ','
               << layer_indices_[i] << '\n';
    }

    return true;
}

const std::vector<double>& MultiLayerSteadyStateProblem::temperatures() const {
    return temperatures_;
}

const std::vector<double>& MultiLayerSteadyStateProblem::x_coordinates() const {
    return x_coordinates_;
}

const std::vector<double>& MultiLayerSteadyStateProblem::interface_temperatures() const {
    return interface_temperatures_;
}

double MultiLayerSteadyStateProblem::heat_flux() const {
    return heat_flux_;
}

double MultiLayerSteadyStateProblem::total_resistance() const {
    return total_resistance_;
}
