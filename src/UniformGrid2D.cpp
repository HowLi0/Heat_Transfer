#include "UniformGrid2D.h"

#include <stdexcept>

UniformGrid2D::UniformGrid2D(double width, double height, std::size_t nx, std::size_t ny)
    : width_(width), height_(height), nx_(nx), ny_(ny) {
    if (width_ <= 0.0 || height_ <= 0.0) {
        throw std::invalid_argument("grid width and height must be positive");
    }
    if (nx_ < 3 || ny_ < 3) {
        throw std::invalid_argument("grid resolution must be at least 3x3");
    }
    dx_ = width_ / static_cast<double>(nx_ - 1);
    dy_ = height_ / static_cast<double>(ny_ - 1);
}

double UniformGrid2D::width() const { return width_; }
double UniformGrid2D::height() const { return height_; }
std::size_t UniformGrid2D::nx() const { return nx_; }
std::size_t UniformGrid2D::ny() const { return ny_; }
double UniformGrid2D::dx() const { return dx_; }
double UniformGrid2D::dy() const { return dy_; }
double UniformGrid2D::x(std::size_t i) const { return static_cast<double>(i) * dx_; }
double UniformGrid2D::y(std::size_t j) const { return static_cast<double>(j) * dy_; }
std::size_t UniformGrid2D::index(std::size_t i, std::size_t j) const { return j * nx_ + i; }
