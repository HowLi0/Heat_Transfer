#pragma once

#include "DirichletBoundary2D.h"
#include "HeatMaterial.h"
#include "UniformGrid2D.h"

#include <cstddef>
#include <vector>

struct HeatSource2D {
    double x = 0.0;
    double y = 0.0;
    double radius = 0.0;
    double volumetric_heat = 0.0;
};

// Solver module: Gauss-Seidel for 2D steady conduction.
class GaussSeidel2DSolver {
public:
    GaussSeidel2DSolver(const UniformGrid2D& grid,
                        const HeatMaterial& material,
                        std::size_t max_iterations,
                        double tolerance);

    void solve(std::vector<double>& temperatures,
               const std::vector<HeatSource2D>& local_sources,
               const DirichletBoundary2D& boundary) const;

    std::size_t iterations() const;
    double final_residual() const;

private:
    double source_at(double x_coord, double y_coord, const std::vector<HeatSource2D>& local_sources) const;

    const UniformGrid2D& grid_;
    const HeatMaterial& material_;
    std::size_t max_iterations_ = 0;
    double tolerance_ = 0.0;
    mutable std::size_t iterations_ = 0;
    mutable double final_residual_ = 0.0;
};
