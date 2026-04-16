#pragma once

// Material module: stores thermal conductivity k.
class HeatMaterial {
public:
    explicit HeatMaterial(double thermal_conductivity = 10.0);

    double thermal_conductivity() const;

private:
    double thermal_conductivity_ = 10.0;
};
