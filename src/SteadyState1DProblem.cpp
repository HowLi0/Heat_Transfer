#include "SteadyState1DProblem.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

// -----------------------------------------------------------------------------
// 1D Steady-State Heat Conduction (无内热源)
//
// 控制方程：
//   d2T/dx2 = 0
//
// 对应解析解（线性温度分布）：
//   T(x) = T_left + (x/L) * (T_right - T_left)
//
// 热流（按本项目约定使用总热流 Q，单位 W）：
//   Q = k * A * (T_left - T_right) / L
//
// 热阻：
//   R_th = L / (k * A)
//
// 因此也可写成：
//   Q = DeltaT / R_th
// -----------------------------------------------------------------------------

SteadyState1DProblem::SteadyState1DProblem(SteadyState1DConfig config)
    : config_(config) {
    validate_config();
    node_spacing_ = config_.length / static_cast<double>(config_.node_count - 1);
}

void SteadyState1DProblem::validate_config() const {
    if (config_.length <= 0.0) {
        throw std::invalid_argument("length must be positive");
    }
    if (config_.area <= 0.0) {
        throw std::invalid_argument("area must be positive");
    }
    if (config_.thermal_conductivity <= 0.0) {
        throw std::invalid_argument("thermal_conductivity must be positive");
    }
    if (config_.node_count < 2) {
        throw std::invalid_argument("node_count must be at least 2");
    }
}

void SteadyState1DProblem::build_linear_profile() {
    temperatures_.assign(config_.node_count, 0.0);

    for (std::size_t i = 0; i < config_.node_count; ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        const double fraction = x / config_.length;
        // Formula: T(x) = T_left + (x/L)*(T_right - T_left)
        temperatures_[i] = config_.left_temperature + fraction * (config_.right_temperature - config_.left_temperature);
    }

    // Formula: Q = k*A*(T_left - T_right)/L
    const double delta_temperature = config_.left_temperature - config_.right_temperature;
    heat_flux_ = config_.thermal_conductivity * config_.area * delta_temperature / config_.length;
}

void SteadyState1DProblem::solve() {
    build_linear_profile();
}

bool SteadyState1DProblem::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,heat_flux,thermal_resistance\n";
    const double resistance = thermal_resistance();
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        output << x << ',' << temperatures_[i] << ',' << heat_flux_ << ',' << resistance << '\n';
    }

    return true;
}

const std::vector<double>& SteadyState1DProblem::temperatures() const {
    return temperatures_;
}

double SteadyState1DProblem::heat_flux() const {
    return heat_flux_;
}

double SteadyState1DProblem::thermal_resistance() const {
    // Formula: R_th = L/(k*A)
    return config_.length / (config_.thermal_conductivity * config_.area);
}

double SteadyState1DProblem::node_spacing() const {
    return node_spacing_;
}
