#include "AdvectionDiffusion1DProblem.h"

#include "TridiagonalSolver.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>

AdvectionDiffusion1DProblem::AdvectionDiffusion1DProblem(AdvectionDiffusion1DConfig config)
    : config_(config) {
    validate_config();
    dx_ = config_.length / static_cast<double>(config_.node_count - 1);
    temperatures_.assign(config_.node_count, 0.0);
}

void AdvectionDiffusion1DProblem::validate_config() const {
    if (config_.length <= 0.0) {
        throw std::invalid_argument("length must be positive");
    }
    if (config_.node_count < 3) {
        throw std::invalid_argument("node_count must be at least 3");
    }
    if (config_.diffusivity <= 0.0) {
        throw std::invalid_argument("diffusivity must be positive");
    }
}

void AdvectionDiffusion1DProblem::solve() {
    const std::size_t n_total = config_.node_count;
    const std::size_t n_interior = n_total - 2;

    temperatures_.assign(n_total, 0.0);
    temperatures_.front() = config_.left_temperature;
    temperatures_.back() = config_.right_temperature;

    if (n_interior == 0) {
        return;
    }

    std::vector<double> lower(n_interior, 0.0);
    std::vector<double> diagonal(n_interior, 0.0);
    std::vector<double> upper(n_interior, 0.0);
    std::vector<double> rhs(n_interior, 0.0);

    const double diffusion_coeff = config_.diffusivity / (dx_ * dx_);
    const double a_w = diffusion_coeff + std::max(config_.velocity, 0.0) / dx_;
    const double a_e = diffusion_coeff + std::max(-config_.velocity, 0.0) / dx_;
    const double a_p = a_w + a_e;

    for (std::size_t row = 0; row < n_interior; ++row) {
        lower[row] = -a_w;
        diagonal[row] = a_p;
        upper[row] = -a_e;
        rhs[row] = 0.0;
    }

    lower[0] = 0.0;
    rhs[0] += a_w * config_.left_temperature;
    upper[n_interior - 1] = 0.0;
    rhs[n_interior - 1] += a_e * config_.right_temperature;

    TridiagonalSolver solver;
    const std::vector<double> interior_solution = solver.solve(lower, diagonal, upper, rhs);

    for (std::size_t i = 0; i < n_interior; ++i) {
        temperatures_[i + 1] = interior_solution[i];
    }
}

bool AdvectionDiffusion1DProblem::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,velocity,diffusivity,peclet_cell,peclet_domain\n";
    for (std::size_t i = 0; i < temperatures_.size(); ++i) {
        output << x(i) << ',' << temperatures_[i] << ',' << velocity() << ',' << diffusivity() << ',' << peclet_number_cell() << ','
               << peclet_number_domain() << '\n';
    }

    return true;
}

const std::vector<double>& AdvectionDiffusion1DProblem::temperatures() const {
    return temperatures_;
}

double AdvectionDiffusion1DProblem::temperature(std::size_t i) const {
    return temperatures_.at(i);
}

std::size_t AdvectionDiffusion1DProblem::node_count() const {
    return config_.node_count;
}

double AdvectionDiffusion1DProblem::node_spacing() const {
    return dx_;
}

double AdvectionDiffusion1DProblem::velocity() const {
    return config_.velocity;
}

double AdvectionDiffusion1DProblem::diffusivity() const {
    return config_.diffusivity;
}

double AdvectionDiffusion1DProblem::peclet_number_cell() const {
    return config_.velocity * dx_ / config_.diffusivity;
}

double AdvectionDiffusion1DProblem::peclet_number_domain() const {
    return config_.velocity * config_.length / config_.diffusivity;
}

double AdvectionDiffusion1DProblem::x(std::size_t i) const {
    return static_cast<double>(i) * dx_;
}
