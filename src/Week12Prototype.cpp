#include "Week12Prototype.h"

#include "ImplicitHeat1DProblem.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::string trim_copy(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::vector<double> parse_double_list(const std::string& value_text) {
    std::vector<double> values;
    std::stringstream ss(value_text);
    std::string token;

    while (std::getline(ss, token, ',')) {
        const std::string trimmed = trim_copy(token);
        if (trimmed.empty()) {
            continue;
        }
        values.push_back(std::stod(trimmed));
    }

    return values;
}

}  // namespace

Week12Prototype::Week12Prototype(std::string config_file_path)
    : config_file_path_(std::move(config_file_path)) {}

void Week12Prototype::load_config_from_file() {
    std::ifstream input(config_file_path_);
    if (!input.is_open()) {
        throw std::runtime_error("cannot open config file: " + config_file_path_);
    }

    Week12PrototypeConfig loaded = config_;

    std::string line;
    while (std::getline(input, line)) {
        const std::string trimmed_line = trim_copy(line);
        if (trimmed_line.empty() || trimmed_line[0] == '#') {
            continue;
        }

        const auto equal_pos = trimmed_line.find('=');
        if (equal_pos == std::string::npos) {
            continue;
        }

        const std::string key = trim_copy(trimmed_line.substr(0, equal_pos));
        const std::string value = trim_copy(trimmed_line.substr(equal_pos + 1));

        if (key == "length") {
            loaded.length = std::stod(value);
        } else if (key == "thermal_conductivity") {
            loaded.thermal_conductivity = std::stod(value);
        } else if (key == "density") {
            loaded.density = std::stod(value);
        } else if (key == "specific_heat") {
            loaded.specific_heat = std::stod(value);
        } else if (key == "left_temperature") {
            loaded.left_temperature = std::stod(value);
        } else if (key == "right_temperature") {
            loaded.right_temperature = std::stod(value);
        } else if (key == "initial_temperature") {
            loaded.initial_temperature = std::stod(value);
        } else if (key == "time_step") {
            loaded.time_step = std::stod(value);
        } else if (key == "final_time") {
            loaded.final_time = std::stod(value);
        } else if (key == "node_count") {
            loaded.node_count = static_cast<std::size_t>(std::stoul(value));
        } else if (key == "scan_time_steps") {
            loaded.scan_time_steps = parse_double_list(value);
        }
    }

    config_ = loaded;
    validate_config();
}

void Week12Prototype::validate_config() const {
    if (config_.length <= 0.0) {
        throw std::invalid_argument("length must be positive");
    }
    if (config_.thermal_conductivity <= 0.0) {
        throw std::invalid_argument("thermal_conductivity must be positive");
    }
    if (config_.density <= 0.0) {
        throw std::invalid_argument("density must be positive");
    }
    if (config_.specific_heat <= 0.0) {
        throw std::invalid_argument("specific_heat must be positive");
    }
    if (config_.time_step <= 0.0) {
        throw std::invalid_argument("time_step must be positive");
    }
    if (config_.final_time <= 0.0) {
        throw std::invalid_argument("final_time must be positive");
    }
    if (config_.node_count < 3) {
        throw std::invalid_argument("node_count must be at least 3");
    }
    if (config_.scan_time_steps.empty()) {
        throw std::invalid_argument("scan_time_steps must not be empty");
    }
    for (double dt : config_.scan_time_steps) {
        if (dt <= 0.0) {
            throw std::invalid_argument("all scan_time_steps must be positive");
        }
    }
}

void Week12Prototype::build_steady_reference() {
    const double dx = config_.length / static_cast<double>(config_.node_count - 1);

    x_coordinates_.assign(config_.node_count, 0.0);
    steady_reference_.assign(config_.node_count, 0.0);

    for (std::size_t i = 0; i < config_.node_count; ++i) {
        const double x = static_cast<double>(i) * dx;
        x_coordinates_[i] = x;
        const double fraction = x / config_.length;
        steady_reference_[i] = config_.left_temperature + fraction * (config_.right_temperature - config_.left_temperature);
    }
}

void Week12Prototype::evaluate_errors(const std::vector<double>& numerical,
                                      double& rmse,
                                      double& max_abs_error) const {
    if (numerical.size() != steady_reference_.size()) {
        throw std::runtime_error("numerical and steady reference sizes do not match");
    }

    double sum_square = 0.0;
    double max_error = 0.0;
    for (std::size_t i = 0; i < numerical.size(); ++i) {
        const double error = numerical[i] - steady_reference_[i];
        sum_square += error * error;
        max_error = std::max(max_error, std::abs(error));
    }

    rmse = std::sqrt(sum_square / static_cast<double>(numerical.size()));
    max_abs_error = max_error;
}

void Week12Prototype::run() {
    load_config_from_file();
    build_steady_reference();

    ImplicitHeat1DConfig base_config;
    base_config.length = config_.length;
    base_config.thermal_conductivity = config_.thermal_conductivity;
    base_config.density = config_.density;
    base_config.specific_heat = config_.specific_heat;
    base_config.left_temperature = config_.left_temperature;
    base_config.right_temperature = config_.right_temperature;
    base_config.initial_temperature = config_.initial_temperature;
    base_config.time_step = config_.time_step;
    base_config.final_time = config_.final_time;
    base_config.node_count = config_.node_count;

    ImplicitHeat1DProblem base_problem(base_config);
    base_problem.run();

    base_temperatures_ = base_problem.temperatures();
    base_stability_ratio_ = base_problem.stability_ratio();
    base_center_temperature_ = base_temperatures_[base_temperatures_.size() / 2];
    evaluate_errors(base_temperatures_, rmse_to_steady_, max_abs_error_to_steady_);

    scan_records_.clear();
    for (double dt : config_.scan_time_steps) {
        ImplicitHeat1DConfig scan_config = base_config;
        scan_config.time_step = dt;

        ImplicitHeat1DProblem scan_problem(scan_config);
        scan_problem.run();

        double rmse = 0.0;
        double max_abs_error = 0.0;
        evaluate_errors(scan_problem.temperatures(), rmse, max_abs_error);

        Week12ScanRecord record;
        record.time_step = dt;
        record.final_time = config_.final_time;
        record.stability_ratio = scan_problem.stability_ratio();
        record.center_temperature = scan_problem.temperatures()[scan_problem.temperatures().size() / 2];
        record.rmse_to_steady = rmse;
        record.max_abs_error_to_steady = max_abs_error;
        scan_records_.push_back(record);
    }
}

bool Week12Prototype::save_profile_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "x,temperature,steady_reference,error_to_steady,stability_ratio\n";
    for (std::size_t i = 0; i < base_temperatures_.size(); ++i) {
        const double error = base_temperatures_[i] - steady_reference_[i];
        output << x_coordinates_[i] << ',' << base_temperatures_[i] << ',' << steady_reference_[i] << ',' << error << ','
               << base_stability_ratio_ << '\n';
    }

    return true;
}

bool Week12Prototype::save_validation_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "metric,value\n";
    output << "rmse_to_steady," << rmse_to_steady_ << '\n';
    output << "max_abs_error_to_steady," << max_abs_error_to_steady_ << '\n';
    output << "center_temperature," << base_center_temperature_ << '\n';
    output << "stability_ratio," << base_stability_ratio_ << '\n';

    return true;
}

bool Week12Prototype::save_scan_csv(const std::string& file_path) const {
    const std::filesystem::path output_path(file_path);
    if (output_path.has_parent_path()) {
        std::filesystem::create_directories(output_path.parent_path());
    }

    std::ofstream output(output_path);
    if (!output.is_open()) {
        return false;
    }

    output << "time_step,final_time,stability_ratio,center_temperature,rmse_to_steady,max_abs_error_to_steady\n";
    for (const auto& record : scan_records_) {
        output << record.time_step << ',' << record.final_time << ',' << record.stability_ratio << ',' << record.center_temperature << ','
               << record.rmse_to_steady << ',' << record.max_abs_error_to_steady << '\n';
    }

    return true;
}

const Week12PrototypeConfig& Week12Prototype::config() const {
    return config_;
}

double Week12Prototype::base_stability_ratio() const {
    return base_stability_ratio_;
}

double Week12Prototype::base_center_temperature() const {
    return base_center_temperature_;
}

double Week12Prototype::rmse_to_steady() const {
    return rmse_to_steady_;
}

double Week12Prototype::max_abs_error_to_steady() const {
    return max_abs_error_to_steady_;
}
