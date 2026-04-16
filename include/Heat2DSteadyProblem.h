#pragma once

#include "DirichletBoundary2D.h"
#include "GaussSeidel2DSolver.h"
#include "HeatMaterial.h"
#include "UniformGrid2D.h"

#include <cstddef>
#include <string>
#include <vector>

struct Heat2DSteadyConfig {
    double width = 0.1;
    double height = 0.1;
    std::size_t nx = 41;
    std::size_t ny = 41;

    double thermal_conductivity = 10.0;

    double left_temperature = 373.15;
    double right_temperature = 293.15;
    double top_temperature = 293.15;
    double bottom_temperature = 293.15;

    std::size_t max_iterations = 20000;
    double tolerance = 1e-6;

    std::vector<HeatSource2D> local_sources;
};

class Heat2DSteadyProblem {
public:
    explicit Heat2DSteadyProblem(Heat2DSteadyConfig config);

    void solve();
    bool save_field_csv(const std::string& file_path) const;

    double temperature(std::size_t i, std::size_t j) const;
    double x(std::size_t i) const;
    double y(std::size_t j) const;

    std::size_t nx() const;
    std::size_t ny() const;
    double dx() const;
    double dy() const;

    std::size_t iterations() const;
    double final_residual() const;
    double min_temperature() const;
    double max_temperature() const;

private:
    void validate_config() const;
    void initialize_field();
    std::size_t index(std::size_t i, std::size_t j) const;

    Heat2DSteadyConfig config_;
    HeatMaterial material_;
    UniformGrid2D grid_;
    DirichletBoundary2D boundary_;
    GaussSeidel2DSolver solver_;
    std::vector<double> temperatures_;

    std::size_t iterations_ = 0;
    double final_residual_ = 0.0;
    double min_temperature_ = 0.0;
    double max_temperature_ = 0.0;
};
