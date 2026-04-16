#include "Heat1DProblem.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <stdexcept>

// -----------------------------------------------------------------------------
// 1D Transient Heat Conduction (显式有限差分)
//
// 控制方程：
//   dT/dt = alpha * d2T/dx2
//
// 其中：
//   alpha = k / (rho * cp)
//   k     导热系数
//   rho   密度
//   cp    比热容
//
// 空间离散（节点 i）+ 时间离散（时间层 n）后：
//   T_i^(n+1) = T_i^n + r * (T_(i+1)^n - 2*T_i^n + T_(i-1)^n)
//
// 稳定性条件（显式格式）：
//   r = alpha * dt / dx^2 <= 0.5
//
// 边界条件（Dirichlet）：
//   T_left  = 常数
//   T_right = 常数
// -----------------------------------------------------------------------------

Heat1DProblem::Heat1DProblem(Heat1DConfig config)
    : config_(config) {
    // Ensure user inputs are physically and numerically meaningful.
    validate_config();
    // Uniform grid spacing: dx = L/(N-1).
    node_spacing_ = config_.length / static_cast<double>(config_.node_count - 1);
    initialize_temperature();
}

void Heat1DProblem::validate_config() const {
    if (config_.length <= 0.0) {
        throw std::invalid_argument("length must be positive");
    }
    if (config_.thermal_conductivity <= 0.0) {
        throw std::invalid_argument("thermal_conductivity must be positive");
    }
    if (config_.density <= 0.0) {
        throw std::invalid_argument("density must be positive");
    }
    if (config_.specific_heat <= 0.0) {
        throw std::invalid_argument("specific_heat must be positive");
    }
    if (config_.time_step <= 0.0) {
        throw std::invalid_argument("time_step must be positive");
    }
    if (config_.final_time <= 0.0) {
        throw std::invalid_argument("final_time must be positive");
    }
    if (config_.node_count < 3) {
        throw std::invalid_argument("node_count must be at least 3");
    }
}

double Heat1DProblem::alpha() const {
    // Formula: alpha = k/(rho*cp)
    // Physical meaning: larger alpha -> faster thermal diffusion.
    return config_.thermal_conductivity / (config_.density * config_.specific_heat);
}

void Heat1DProblem::initialize_temperature() {
    // Start from a uniform initial field.
    temperatures_.assign(config_.node_count, config_.initial_temperature);
    // Enforce boundary temperatures at both ends.
    temperatures_.front() = config_.left_temperature;
    temperatures_.back() = config_.right_temperature;
}

void Heat1DProblem::step_explicit() {
    // Formula: r = alpha*dt/dx^2
    // Explicit scheme requires r <= 0.5 for stability in 1D diffusion.
    const double r = alpha() * config_.time_step / (node_spacing_ * node_spacing_);
    if (r > 0.5) {
        throw std::runtime_error("explicit scheme is unstable: reduce time_step or increase node_count");
    }

    // next holds T^(n+1), temperatures_ holds T^n.
    std::vector<double> next = temperatures_;
    for (std::size_t i = 1; i + 1 < temperatures_.size(); ++i) {
        // Discrete update:
        // T_i^(n+1) = T_i^n + r*(T_(i+1)^n - 2*T_i^n + T_(i-1)^n)
        next[i] = temperatures_[i] + r * (temperatures_[i + 1] - 2.0 * temperatures_[i] + temperatures_[i - 1]);
    }

    // Keep Dirichlet boundaries fixed every step.
    next.front() = config_.left_temperature;
    next.back() = config_.right_temperature;
    temperatures_ = std::move(next);
}

void Heat1DProblem::run() {
    // March in time until reaching final_time.
    while (current_time_ < config_.final_time) {
        step_explicit();
        current_time_ += config_.time_step;
    }
}

bool Heat1DProblem::save_profile_csv(const std::string& file_path) const {
    // Save only the final profile for this starter version.
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature\n";
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        output << x << ',' << temperatures_[i] << '\n';
    }

    return true;
}

const std::vector<double>& Heat1DProblem::temperatures() const {
    return temperatures_;
}

double Heat1DProblem::current_time() const {
    return current_time_;
}

double Heat1DProblem::node_spacing() const {
    return node_spacing_;
}
