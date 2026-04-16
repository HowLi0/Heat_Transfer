#pragma once

#include <cstddef>
#include <string>
#include <vector>

struct Week12PrototypeConfig {
    double length = 0.02;
    double thermal_conductivity = 205.0;
    double density = 2700.0;
    double specific_heat = 900.0;
    double left_temperature = 373.15;
    double right_temperature = 293.15;
    double initial_temperature = 293.15;
    double time_step = 0.005;
    double final_time = 2.0;
    std::size_t node_count = 41;

    std::vector<double> scan_time_steps = {0.001, 0.005, 0.01, 0.02};
};

struct Week12ScanRecord {
    double time_step = 0.0;
    double final_time = 0.0;
    double stability_ratio = 0.0;
    double center_temperature = 0.0;
    double rmse_to_steady = 0.0;
    double max_abs_error_to_steady = 0.0;
};

class Week12Prototype {
public:
    explicit Week12Prototype(std::string config_file_path);

    void run();

    bool save_profile_csv(const std::string& file_path) const;
    bool save_validation_csv(const std::string& file_path) const;
    bool save_scan_csv(const std::string& file_path) const;

    const Week12PrototypeConfig& config() const;
    double base_stability_ratio() const;
    double base_center_temperature() const;
    double rmse_to_steady() const;
    double max_abs_error_to_steady() const;

private:
    void load_config_from_file();
    void validate_config() const;
    void build_steady_reference();
    void evaluate_errors(const std::vector<double>& numerical,
                         double& rmse,
                         double& max_abs_error) const;

    std::string config_file_path_;
    Week12PrototypeConfig config_;
    std::vector<double> x_coordinates_;
    std::vector<double> base_temperatures_;
    std::vector<double> steady_reference_;
    std::vector<Week12ScanRecord> scan_records_;
    double base_stability_ratio_ = 0.0;
    double base_center_temperature_ = 0.0;
    double rmse_to_steady_ = 0.0;
    double max_abs_error_to_steady_ = 0.0;
};
