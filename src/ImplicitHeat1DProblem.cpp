#include "ImplicitHeat1DProblem.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

ImplicitHeat1DProblem::ImplicitHeat1DProblem(ImplicitHeat1DConfig config)
    : config_(config) {
    validate_config();
    node_spacing_ = config_.length / static_cast<double>(config_.node_count - 1);
    initialize_temperature();
}

void ImplicitHeat1DProblem::validate_config() const {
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

double ImplicitHeat1DProblem::alpha() const {
    // Formula: alpha = k/(rho*cp)
    return config_.thermal_conductivity / (config_.density * config_.specific_heat);
}

double ImplicitHeat1DProblem::stability_ratio() const {
    // Formula: r = alpha*dt/dx^2
    return alpha() * config_.time_step / (node_spacing_ * node_spacing_);
}

void ImplicitHeat1DProblem::initialize_temperature() {
    temperatures_.assign(config_.node_count, config_.initial_temperature);
    temperatures_.front() = config_.left_temperature;
    temperatures_.back() = config_.right_temperature;
}

void ImplicitHeat1DProblem::step_implicit() {
    const std::size_t unknown_count = config_.node_count - 2;
    const double r = stability_ratio();

    std::vector<double> lower(unknown_count, -r);
    std::vector<double> diagonal(unknown_count, 1.0 + 2.0 * r);
    std::vector<double> upper(unknown_count, -r);
    std::vector<double> rhs(unknown_count, 0.0);

    lower.front() = 0.0;
    upper.back() = 0.0;

    for (std::size_t j = 0; j < unknown_count; ++j) {
        const std::size_t i = j + 1;
        rhs[j] = temperatures_[i];
    }

    // Move known Dirichlet boundary terms to RHS.
    rhs.front() += r * config_.left_temperature;
    rhs.back() += r * config_.right_temperature;

    const std::vector<double> solution = solver_.solve(lower, diagonal, upper, rhs);

    std::vector<double> next = temperatures_;
    for (std::size_t j = 0; j < unknown_count; ++j) {
        next[j + 1] = solution[j];
    }
    next.front() = config_.left_temperature;
    next.back() = config_.right_temperature;

    temperatures_ = std::move(next);
}

void ImplicitHeat1DProblem::run() {
    while (current_time_ < config_.final_time) {
        step_implicit();
        current_time_ += config_.time_step;
    }
}

bool ImplicitHeat1DProblem::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,stability_ratio\n";
    const double r = stability_ratio();
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        const double x = node_spacing_ * static_cast<double>(i);
        output << x << ',' << temperatures_[i] << ',' << r << '\n';
    }

    return true;
}

const std::vector<double>& ImplicitHeat1DProblem::temperatures() const {
    return temperatures_;
}

double ImplicitHeat1DProblem::current_time() const {
    return current_time_;
}

double ImplicitHeat1DProblem::node_spacing() const {
    return node_spacing_;
}
