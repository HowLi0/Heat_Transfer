#include "GaussSeidel2DSolver.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

GaussSeidel2DSolver::GaussSeidel2DSolver(const UniformGrid2D& grid,
                                         const HeatMaterial& material,
                                         std::size_t max_iterations,
                                         double tolerance)
    : grid_(grid), material_(material), max_iterations_(max_iterations), tolerance_(tolerance) {
    if (max_iterations_ == 0) {
        throw std::invalid_argument("max_iterations must be positive");
    }
    if (tolerance_ <= 0.0) {
        throw std::invalid_argument("tolerance must be positive");
    }
}

double GaussSeidel2DSolver::source_at(double x_coord, double y_coord, const std::vector<HeatSource2D>& local_sources) const {
    double total_source = 0.0;
    for (const auto& source : local_sources) {
        const double dx = x_coord - source.x;
        const double dy = y_coord - source.y;
        const double distance_squared = dx * dx + dy * dy;
        if (distance_squared <= source.radius * source.radius) {
            total_source += source.volumetric_heat;
        }
    }
    return total_source;
}

void GaussSeidel2DSolver::solve(std::vector<double>& temperatures,
                                const std::vector<HeatSource2D>& local_sources,
                                const DirichletBoundary2D& boundary) const {
    if (temperatures.size() != grid_.nx() * grid_.ny()) {
        throw std::invalid_argument("temperature field size does not match grid size");
    }

    const double inv_dx2 = 1.0 / (grid_.dx() * grid_.dx());
    const double inv_dy2 = 1.0 / (grid_.dy() * grid_.dy());
    const double denominator = 2.0 * inv_dx2 + 2.0 * inv_dy2;

    iterations_ = 0;
    final_residual_ = 0.0;

    for (std::size_t iter = 0; iter < max_iterations_; ++iter) {
        double max_delta = 0.0;

        for (std::size_t j = 1; j + 1 < grid_.ny(); ++j) {
            for (std::size_t i = 1; i + 1 < grid_.nx(); ++i) {
                const double updated_temperature =
                    ((temperatures[grid_.index(i + 1, j)] + temperatures[grid_.index(i - 1, j)]) * inv_dx2 +
                     (temperatures[grid_.index(i, j + 1)] + temperatures[grid_.index(i, j - 1)]) * inv_dy2 +
                     source_at(grid_.x(i), grid_.y(j), local_sources) / material_.thermal_conductivity()) /
                    denominator;

                const std::size_t idx = grid_.index(i, j);
                const double delta = std::abs(updated_temperature - temperatures[idx]);
                max_delta = std::max(max_delta, delta);
                temperatures[idx] = updated_temperature;
            }
        }

        boundary.apply(temperatures, grid_);

        iterations_ = iter + 1;
        final_residual_ = max_delta;
        if (max_delta < tolerance_) {
            break;
        }
    }
}

std::size_t GaussSeidel2DSolver::iterations() const { return iterations_; }
double GaussSeidel2DSolver::final_residual() const { return final_residual_; }
