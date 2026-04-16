#include "HeatMaterial.h"

HeatMaterial::HeatMaterial(double thermal_conductivity)
    : thermal_conductivity_(thermal_conductivity) {}

double HeatMaterial::thermal_conductivity() const {
    return thermal_conductivity_;
}
