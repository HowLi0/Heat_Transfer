#include "ConvectionBoundarySteady1DProblem.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

ConvectionBoundarySteady1DProblem::ConvectionBoundarySteady1DProblem(ConvectionBoundarySteady1DConfig config)
    : config_(config) {
    validate_config();
    node_spacing_ = config_.length / static_cast<double>(config_.node_count - 1);
}

void ConvectionBoundarySteady1DProblem::validate_config() const {
    if (config_.length <= 0.0) {
        throw std::invalid_argument("length must be positive");
    }
    if (config_.area <= 0.0) {
        throw std::invalid_argument("area must be positive");
    }
    if (config_.thermal_conductivity <= 0.0) {
        throw std::invalid_argument("thermal_conductivity must be positive");
    }
    if (config_.convection_coefficient <= 0.0) {
        throw std::invalid_argument("convection_coefficient must be positive");
    }
    if (config_.enable_radiation && (config_.emissivity < 0.0 || config_.emissivity > 1.0)) {
        throw std::invalid_argument("emissivity must be within [0, 1]");
    }
    if (config_.enable_radiation && config_.stefan_boltzmann <= 0.0) {
        throw std::invalid_argument("stefan_boltzmann must be positive");
    }
    if (config_.enable_radiation && config_.radiation_linearization_temperature < 0.0) {
        throw std::invalid_argument("radiation_linearization_temperature must be non-negative");
    }
    if (config_.node_count < 2) {
        throw std::invalid_argument("node_count must be at least 2");
    }
}

void ConvectionBoundarySteady1DProblem::build_profile() {
    // Formula: R_cond = L/(k*A)
    const double conduction_resistance = config_.length / (config_.thermal_conductivity * config_.area);

    // Simplified linearized radiation coefficient:
    // h_rad = 4*epsilon*sigma*T_ref^3
    radiation_coefficient_ = 0.0;
    if (config_.enable_radiation) {
        const double reference_temperature =
            (config_.radiation_linearization_temperature > 0.0)
                ? config_.radiation_linearization_temperature
                : 0.5 * (config_.left_temperature + config_.surroundings_temperature);
        radiation_coefficient_ =
            4.0 * config_.emissivity * config_.stefan_boltzmann * reference_temperature * reference_temperature * reference_temperature;
    }

    // Total boundary transfer coefficient (convection + linearized radiation).
    total_boundary_coefficient_ = config_.convection_coefficient + radiation_coefficient_;

    // Effective sink temperature for combined boundary flux:
    // q = h_conv*(Ts - T_air) + h_rad*(Ts - T_sur) = h_total*(Ts - T_eff)
    effective_ambient_temperature_ =
        (config_.convection_coefficient * config_.ambient_temperature +
         radiation_coefficient_ * config_.surroundings_temperature) /
        total_boundary_coefficient_;

    // Formula: R_boundary = 1/(h_total*A), R_total = R_cond + R_boundary
    const double boundary_resistance = 1.0 / (total_boundary_coefficient_ * config_.area);
    total_resistance_ = conduction_resistance + boundary_resistance;

    // Formula: Q = (T_left - T_eff)/R_total
    heat_flux_ = (config_.left_temperature - effective_ambient_temperature_) / total_resistance_;

    // Formula: T_surface = T_eff + Q*R_boundary
    surface_temperature_ = effective_ambient_temperature_ + heat_flux_ * boundary_resistance;

    temperatures_.assign(config_.node_count, 0.0);
    for (std::size_t i = 0; i < config_.node_count; ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        const double fraction = x / config_.length;
        // Linear profile inside the solid from left wall to convective surface.
        temperatures_[i] = config_.left_temperature + fraction * (surface_temperature_ - config_.left_temperature);
    }
}

void ConvectionBoundarySteady1DProblem::solve() {
    build_profile();
}

bool ConvectionBoundarySteady1DProblem::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,heat_flux,total_resistance,surface_temperature,h_convection,h_radiation,h_total,effective_ambient_temperature\n";
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        output << x << ','
               << temperatures_[i] << ','
               << heat_flux_ << ','
               << total_resistance_ << ','
               << surface_temperature_ << ','
               << config_.convection_coefficient << ','
               << radiation_coefficient_ << ','
               << total_boundary_coefficient_ << ','
               << effective_ambient_temperature_ << '\n';
    }

    return true;
}

const std::vector<double>& ConvectionBoundarySteady1DProblem::temperatures() const {
    return temperatures_;
}

double ConvectionBoundarySteady1DProblem::heat_flux() const {
    return heat_flux_;
}

double ConvectionBoundarySteady1DProblem::total_resistance() const {
    return total_resistance_;
}

double ConvectionBoundarySteady1DProblem::surface_temperature() const {
    return surface_temperature_;
}

double ConvectionBoundarySteady1DProblem::radiation_coefficient() const {
    return radiation_coefficient_;
}

double ConvectionBoundarySteady1DProblem::total_boundary_coefficient() const {
    return total_boundary_coefficient_;
}

double ConvectionBoundarySteady1DProblem::effective_ambient_temperature() const {
    return effective_ambient_temperature_;
}

double ConvectionBoundarySteady1DProblem::node_spacing() const {
    return node_spacing_;
}
