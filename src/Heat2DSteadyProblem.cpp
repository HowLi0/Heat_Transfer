#include "Heat2DSteadyProblem.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>

Heat2DSteadyProblem::Heat2DSteadyProblem(Heat2DSteadyConfig config)
    : config_(config),
      material_(config_.thermal_conductivity),
      grid_(config_.width, config_.height, config_.nx, config_.ny),
      boundary_{config_.left_temperature, config_.right_temperature, config_.top_temperature, config_.bottom_temperature},
      solver_(grid_, material_, config_.max_iterations, config_.tolerance) {
    validate_config();
    initialize_field();
}

void Heat2DSteadyProblem::validate_config() const {
    if (config_.thermal_conductivity <= 0.0) {
        throw std::invalid_argument("thermal_conductivity must be positive");
    }
    for (const auto& source : config_.local_sources) {
        if (source.radius < 0.0) {
            throw std::invalid_argument("source radius must be non-negative");
        }
    }
}

std::size_t Heat2DSteadyProblem::index(std::size_t i, std::size_t j) const {
    return grid_.index(i, j);
}

void Heat2DSteadyProblem::initialize_field() {
    temperatures_.assign(grid_.nx() * grid_.ny(), 0.0);

    const double average_boundary =
        (config_.left_temperature + config_.right_temperature + config_.top_temperature + config_.bottom_temperature) / 4.0;

    std::fill(temperatures_.begin(), temperatures_.end(), average_boundary);
    boundary_.apply(temperatures_, grid_);
}

void Heat2DSteadyProblem::solve() {
    solver_.solve(temperatures_, config_.local_sources, boundary_);
    iterations_ = solver_.iterations();
    final_residual_ = solver_.final_residual();
    const auto [min_it, max_it] = std::minmax_element(temperatures_.begin(), temperatures_.end());
    min_temperature_ = *min_it;
    max_temperature_ = *max_it;
}

bool Heat2DSteadyProblem::save_field_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,y,temperature,iterations,final_residual\n";
    for (std::size_t j = 0; j < grid_.ny(); ++j) {
        for (std::size_t i = 0; i < grid_.nx(); ++i) {
            output << x(i) << ',' << y(j) << ',' << temperature(i, j) << ',' << iterations_ << ',' << final_residual_ << '\n';
        }
    }

    return true;
}

double Heat2DSteadyProblem::temperature(std::size_t i, std::size_t j) const {
    return temperatures_[index(i, j)];
}

double Heat2DSteadyProblem::x(std::size_t i) const {
    return grid_.x(i);
}

double Heat2DSteadyProblem::y(std::size_t j) const {
    return grid_.y(j);
}

std::size_t Heat2DSteadyProblem::nx() const {
    return grid_.nx();
}

std::size_t Heat2DSteadyProblem::ny() const {
    return grid_.ny();
}

double Heat2DSteadyProblem::dx() const {
    return grid_.dx();
}

double Heat2DSteadyProblem::dy() const {
    return grid_.dy();
}

std::size_t Heat2DSteadyProblem::iterations() const {
    return iterations_;
}

double Heat2DSteadyProblem::final_residual() const {
    return final_residual_;
}

double Heat2DSteadyProblem::min_temperature() const {
    return min_temperature_;
}

double Heat2DSteadyProblem::max_temperature() const {
    return max_temperature_;
}
