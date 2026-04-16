#pragma once

#include <cstddef>

// Grid module: uniform Cartesian mesh.
class UniformGrid2D {
public:
    UniformGrid2D(double width, double height, std::size_t nx, std::size_t ny);

    double width() const;
    double height() const;
    std::size_t nx() const;
    std::size_t ny() const;
    double dx() const;
    double dy() const;
    double x(std::size_t i) const;
    double y(std::size_t j) const;
    std::size_t index(std::size_t i, std::size_t j) const;

private:
    double width_ = 0.0;
    double height_ = 0.0;
    std::size_t nx_ = 0;
    std::size_t ny_ = 0;
    double dx_ = 0.0;
    double dy_ = 0.0;
};
