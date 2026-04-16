#include "AdvectionDiffusion1DProblem.h"
#include "Combustion0DProblem.h"
#include "Heat1DProblem.h"
#include "Heat2DSteadyProblem.h"
#include "ImplicitHeat1DProblem.h"
#include "MultiLayerSteadyStateProblem.h"
#include "ConvectionBoundarySteady1DProblem.h"
#include "SteadyState1DProblem.h"
#include "Week12Prototype.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct PracticeCase {
    std::string name;
    std::string output_file;
    SteadyState1DConfig config;
};

struct MultiLayerPracticeCase {
    std::string name;
    std::string output_file;
    MultiLayerSteadyStateConfig config;
};

struct TransientPracticeCase {
    std::string name;
    std::string output_file;
    Heat1DConfig config;
};

struct ImplicitPracticeCase {
    std::string name;
    std::string output_file;
    ImplicitHeat1DConfig config;
};

struct ConvectionPracticeCase {
    std::string name;
    std::string output_file;
    ConvectionBoundarySteady1DConfig config;
};

struct TwoDPracticeCase {
    std::string name;
    std::string output_file;
    Heat2DSteadyConfig config;
};

struct AdvectionDiffusionPracticeCase {
    std::string name;
    std::string output_file;
    AdvectionDiffusion1DConfig config;
};

struct CombustionPracticeCase {
    std::string name;
    std::string output_file;
    Combustion0DConfig config;
};

struct Week12PracticeCase {
    std::string name;
    std::string config_file;
    std::string output_profile_file;
    std::string output_validation_file;
    std::string output_scan_file;
};

double calculate_alpha(const Heat1DConfig& config) {
    // Formula: alpha = k/(rho*cp)
    return config.thermal_conductivity / (config.density * config.specific_heat);
}

double calculate_stability_ratio(const Heat1DConfig& config) {
    // Formula: r = alpha*dt/dx^2
    const double dx = config.length / static_cast<double>(config.node_count - 1);
    return calculate_alpha(config) * config.time_step / (dx * dx);
}

PracticeCase make_baseline_case() {
    PracticeCase practice_case;
    practice_case.name = "Case 1: single-layer aluminum bar";
    practice_case.output_file = "result/week2_case1_single_layer.csv";
    practice_case.config.length = 0.02;
    practice_case.config.area = 1.0;
    practice_case.config.thermal_conductivity = 205.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.node_count = 41;
    return practice_case;
}

PracticeCase make_low_conductivity_case() {
    PracticeCase practice_case = make_baseline_case();
    practice_case.name = "Case 2: lower conductivity";
    practice_case.output_file = "result/week2_case2_lower_k.csv";
    practice_case.config.thermal_conductivity = 50.0;
    return practice_case;
}

PracticeCase make_thicker_case() {
    PracticeCase practice_case = make_baseline_case();
    practice_case.name = "Case 3: thicker wall";
    practice_case.output_file = "result/week2_case3_thicker_wall.csv";
    practice_case.config.length = 0.04;
    return practice_case;
}

MultiLayerPracticeCase make_week3_baseline_case() {
    MultiLayerPracticeCase practice_case;
    practice_case.name = "Case 1: aluminum + insulation wall";
    practice_case.output_file = "result/week3_case1_two_layer_wall.csv";
    practice_case.config.area = 1.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.nodes_per_layer = 11;
    practice_case.config.layers = {
        {0.005, 205.0},
        {0.015, 0.04},
    };
    return practice_case;
}

MultiLayerPracticeCase make_week3_thicker_insulation_case() {
    MultiLayerPracticeCase practice_case = make_week3_baseline_case();
    practice_case.name = "Case 2: thicker insulation";
    practice_case.output_file = "result/week3_case2_thicker_insulation.csv";
    practice_case.config.layers = {
        {0.005, 205.0},
        {0.03, 0.04},
    };
    return practice_case;
}

MultiLayerPracticeCase make_week3_three_layer_case() {
    MultiLayerPracticeCase practice_case = make_week3_baseline_case();
    practice_case.name = "Case 3: three-layer wall";
    practice_case.output_file = "result/week3_case3_three_layer.csv";
    practice_case.config.layers = {
        {0.003, 205.0},
        {0.010, 0.04},
        {0.002, 15.0},
    };
    return practice_case;
}

TransientPracticeCase make_week4_early_case() {
    TransientPracticeCase practice_case;
    practice_case.name = "Case 1: early transient";
    practice_case.output_file = "result/week4_case1_early.csv";
    practice_case.config.length = 0.02;
    practice_case.config.thermal_conductivity = 205.0;
    practice_case.config.density = 2700.0;
    practice_case.config.specific_heat = 900.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.initial_temperature = 293.15;
    practice_case.config.time_step = 0.0005;
    practice_case.config.final_time = 0.01;
    practice_case.config.node_count = 41;
    return practice_case;
}

TransientPracticeCase make_week4_middle_case() {
    TransientPracticeCase practice_case = make_week4_early_case();
    practice_case.name = "Case 2: middle transient";
    practice_case.output_file = "result/week4_case2_middle.csv";
    practice_case.config.final_time = 0.05;
    return practice_case;
}

TransientPracticeCase make_week4_late_case() {
    TransientPracticeCase practice_case = make_week4_early_case();
    practice_case.name = "Case 3: later transient";
    practice_case.output_file = "result/week4_case3_late.csv";
    practice_case.config.final_time = 0.2;
    return practice_case;
}

TransientPracticeCase make_week5_coarse_case() {
    TransientPracticeCase practice_case;
    practice_case.name = "Case 1: coarse but stable grid";
    practice_case.output_file = "result/week5_case1_coarse_stable.csv";
    practice_case.config.length = 0.02;
    practice_case.config.thermal_conductivity = 205.0;
    practice_case.config.density = 2700.0;
    practice_case.config.specific_heat = 900.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.initial_temperature = 293.15;
    practice_case.config.time_step = 0.001;
    practice_case.config.final_time = 0.2;
    practice_case.config.node_count = 21;
    return practice_case;
}

TransientPracticeCase make_week5_fine_case() {
    TransientPracticeCase practice_case = make_week5_coarse_case();
    practice_case.name = "Case 2: fine stable grid";
    practice_case.output_file = "result/week5_case2_fine_stable.csv";
    practice_case.config.time_step = 0.0002;
    practice_case.config.node_count = 81;
    return practice_case;
}

TransientPracticeCase make_week5_unstable_case() {
    TransientPracticeCase practice_case = make_week5_coarse_case();
    practice_case.name = "Case 3: intentionally unstable dt";
    practice_case.output_file = "result/week5_case3_unstable.csv";
    practice_case.config.time_step = 0.01;
    return practice_case;
}

ImplicitPracticeCase make_week6_large_dt_case() {
    ImplicitPracticeCase practice_case;
    practice_case.name = "Case 1: implicit with large dt";
    practice_case.output_file = "result/week6_case1_implicit_large_dt.csv";
    practice_case.config.length = 0.02;
    practice_case.config.thermal_conductivity = 205.0;
    practice_case.config.density = 2700.0;
    practice_case.config.specific_heat = 900.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.initial_temperature = 293.15;
    practice_case.config.time_step = 0.01;
    practice_case.config.final_time = 0.2;
    practice_case.config.node_count = 41;
    return practice_case;
}

ImplicitPracticeCase make_week6_very_large_dt_case() {
    ImplicitPracticeCase practice_case = make_week6_large_dt_case();
    practice_case.name = "Case 2: implicit with very large dt";
    practice_case.output_file = "result/week6_case2_implicit_very_large_dt.csv";
    practice_case.config.time_step = 0.05;
    return practice_case;
}

ImplicitPracticeCase make_week6_fine_dt_case() {
    ImplicitPracticeCase practice_case = make_week6_large_dt_case();
    practice_case.name = "Case 3: implicit with finer dt";
    practice_case.output_file = "result/week6_case3_implicit_fine_dt.csv";
    practice_case.config.time_step = 0.001;
    return practice_case;
}

ConvectionPracticeCase make_week7_baseline_case() {
    ConvectionPracticeCase practice_case;
    practice_case.name = "Case 1: convection only";
    practice_case.output_file = "result/week7_case1_convection_only.csv";
    practice_case.config.length = 0.02;
    practice_case.config.area = 1.0;
    practice_case.config.thermal_conductivity = 0.2;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.ambient_temperature = 293.15;
    practice_case.config.surroundings_temperature = 293.15;
    practice_case.config.convection_coefficient = 20.0;
    practice_case.config.enable_radiation = false;
    practice_case.config.emissivity = 0.85;
    practice_case.config.radiation_linearization_temperature = 330.0;
    practice_case.config.node_count = 41;
    return practice_case;
}

ConvectionPracticeCase make_week7_strong_convection_case() {
    ConvectionPracticeCase practice_case = make_week7_baseline_case();
    practice_case.name = "Case 2: convection + moderate radiation";
    practice_case.output_file = "result/week7_case2_with_radiation.csv";
    practice_case.config.enable_radiation = true;
    return practice_case;
}

ConvectionPracticeCase make_week7_weak_convection_case() {
    ConvectionPracticeCase practice_case = make_week7_baseline_case();
    practice_case.name = "Case 3: convection + strong radiation";
    practice_case.output_file = "result/week7_case3_strong_radiation.csv";
    practice_case.config.enable_radiation = true;
    practice_case.config.emissivity = 0.95;
    practice_case.config.radiation_linearization_temperature = 360.0;
    return practice_case;
}

TwoDPracticeCase make_week8_baseline_case() {
    TwoDPracticeCase practice_case;
    practice_case.name = "Case 1: 2D baseline without local source";
    practice_case.output_file = "result/week8_case1_2d_baseline.csv";
    practice_case.config.width = 0.10;
    practice_case.config.height = 0.10;
    practice_case.config.nx = 51;
    practice_case.config.ny = 51;
    practice_case.config.thermal_conductivity = 15.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    practice_case.config.top_temperature = 293.15;
    practice_case.config.bottom_temperature = 293.15;
    practice_case.config.max_iterations = 30000;
    practice_case.config.tolerance = 1e-6;
    return practice_case;
}

TwoDPracticeCase make_week8_local_heating_case() {
    TwoDPracticeCase practice_case = make_week8_baseline_case();
    practice_case.name = "Case 2: local heating spot";
    practice_case.output_file = "result/week8_case2_local_heating.csv";
    practice_case.config.local_sources = {
        {0.06, 0.05, 0.015, 8.0e5},
    };
    return practice_case;
}

TwoDPracticeCase make_week8_heating_cooling_case() {
    TwoDPracticeCase practice_case = make_week8_baseline_case();
    practice_case.name = "Case 3: local heating + cooling";
    practice_case.output_file = "result/week8_case3_heating_cooling.csv";
    practice_case.config.local_sources = {
        {0.03, 0.07, 0.012, 9.0e5},
        {0.08, 0.03, 0.014, -7.0e5},
    };
    return practice_case;
}

AdvectionDiffusionPracticeCase make_week10_pure_diffusion_case() {
    AdvectionDiffusionPracticeCase practice_case;
    practice_case.name = "Case 1: pure diffusion (u = 0)";
    practice_case.output_file = "result/week10_case1_pure_diffusion.csv";
    practice_case.config.length = 0.20;
    practice_case.config.node_count = 101;
    practice_case.config.diffusivity = 1.0e-4;
    practice_case.config.velocity = 0.0;
    practice_case.config.left_temperature = 373.15;
    practice_case.config.right_temperature = 293.15;
    return practice_case;
}

AdvectionDiffusionPracticeCase make_week10_moderate_advection_case() {
    AdvectionDiffusionPracticeCase practice_case = make_week10_pure_diffusion_case();
    practice_case.name = "Case 2: moderate advection to +x";
    practice_case.output_file = "result/week10_case2_moderate_advection.csv";
    practice_case.config.velocity = 0.002;
    return practice_case;
}

AdvectionDiffusionPracticeCase make_week10_strong_advection_case() {
    AdvectionDiffusionPracticeCase practice_case = make_week10_pure_diffusion_case();
    practice_case.name = "Case 3: strong advection to +x";
    practice_case.output_file = "result/week10_case3_strong_advection.csv";
    practice_case.config.velocity = 0.01;
    return practice_case;
}

CombustionPracticeCase make_week11_no_ignition_case() {
    CombustionPracticeCase practice_case;
    practice_case.name = "Case 1: low-temperature heating, no ignition";
    practice_case.output_file = "result/week11_case1_no_ignition.csv";
    practice_case.config.time_step = 0.001;
    practice_case.config.final_time = 4.0;
    practice_case.config.initial_temperature = 500.0;
    practice_case.config.ambient_temperature = 300.0;
    practice_case.config.initial_fuel_mass_fraction = 1.0;
    practice_case.config.pre_exponential_factor = 1.0e6;
    practice_case.config.activation_energy = 110000.0;
    practice_case.config.specific_heat = 1000.0;
    practice_case.config.heat_release_per_mass_fuel = 8.0e5;
    practice_case.config.cooling_rate = 0.12;
    return practice_case;
}

CombustionPracticeCase make_week11_moderate_ignition_case() {
    CombustionPracticeCase practice_case = make_week11_no_ignition_case();
    practice_case.name = "Case 2: moderate ignition and heat release";
    practice_case.output_file = "result/week11_case2_moderate_ignition.csv";
    practice_case.config.initial_temperature = 650.0;
    practice_case.config.pre_exponential_factor = 4.0e6;
    practice_case.config.activation_energy = 100000.0;
    practice_case.config.cooling_rate = 0.05;
    return practice_case;
}

CombustionPracticeCase make_week11_strong_ignition_case() {
    CombustionPracticeCase practice_case = make_week11_no_ignition_case();
    practice_case.name = "Case 3: stronger ignition with weaker cooling";
    practice_case.output_file = "result/week11_case3_strong_ignition.csv";
    practice_case.config.initial_temperature = 700.0;
    practice_case.config.pre_exponential_factor = 4.0e6;
    practice_case.config.activation_energy = 100000.0;
    practice_case.config.cooling_rate = 0.02;
    return practice_case;
}

Week12PracticeCase make_week12_prototype_case() {
    Week12PracticeCase practice_case;
    practice_case.name = "Case 1: input-driven transient prototype";
    practice_case.config_file = "input/week12_prototype_config.txt";
    practice_case.output_profile_file = "result/week12_case1_profile.csv";
    practice_case.output_validation_file = "result/week12_case1_validation.csv";
    practice_case.output_scan_file = "result/week12_case1_time_step_scan.csv";
    return practice_case;
}

void run_case(const PracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        SteadyState1DProblem problem(practice_case.config);
        problem.solve();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const auto& temperatures = problem.temperatures();
        std::cout << "  dx = " << problem.node_spacing() << " m\n";
        std::cout << "  heat flux = " << problem.heat_flux() << " W\n";
        std::cout << "  left boundary temperature  = " << temperatures.front() << " K\n";
        std::cout << "  center temperature         = " << temperatures[temperatures.size() / 2] << " K\n";
        std::cout << "  right boundary temperature = " << temperatures.back() << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const MultiLayerPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        MultiLayerSteadyStateProblem problem(practice_case.config);
        problem.solve();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const auto& interfaces = problem.interface_temperatures();
        std::cout << "  total resistance = " << problem.total_resistance() << " K/W\n";
        std::cout << "  heat flux = " << problem.heat_flux() << " W\n";
        for (std::size_t i = 0; i < interfaces.size(); ++i) {
            std::cout << "  interface T" << i << " = " << interfaces[i] << " K\n";
        }
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const TransientPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    const double alpha = calculate_alpha(practice_case.config);
    const double stability_ratio = calculate_stability_ratio(practice_case.config);
    const double dx = practice_case.config.length / static_cast<double>(practice_case.config.node_count - 1);

    std::cout << "  dx = " << dx << " m\n";
    std::cout << "  alpha = " << alpha << " m^2/s\n";
    std::cout << "  stability ratio r = " << stability_ratio << '\n';

    try {
        Heat1DProblem problem(practice_case.config);
        problem.run();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const auto& temperatures = problem.temperatures();
        std::cout << "  final time = " << std::fixed << std::setprecision(4) << problem.current_time() << " s\n";
        std::cout << "  left boundary temperature  = " << temperatures.front() << " K\n";
        std::cout << "  center temperature         = " << temperatures[temperatures.size() / 2] << " K\n";
        std::cout << "  right boundary temperature = " << temperatures.back() << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const ImplicitPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        ImplicitHeat1DProblem problem(practice_case.config);
        problem.run();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const auto& temperatures = problem.temperatures();
        std::cout << "  dx = " << problem.node_spacing() << " m\n";
        std::cout << "  implicit ratio r = " << problem.stability_ratio() << " (can be > 0.5)\n";
        std::cout << "  final time = " << std::fixed << std::setprecision(4) << problem.current_time() << " s\n";
        std::cout << "  center temperature = " << temperatures[temperatures.size() / 2] << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const ConvectionPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        ConvectionBoundarySteady1DProblem problem(practice_case.config);
        problem.solve();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        std::cout << "  dx = " << problem.node_spacing() << " m\n";
        std::cout << "  total resistance = " << problem.total_resistance() << " K/W\n";
        std::cout << "  heat flux = " << problem.heat_flux() << " W\n";
        std::cout << "  surface temperature = " << problem.surface_temperature() << " K\n";
        std::cout << "  h_rad = " << problem.radiation_coefficient() << " W/(m^2*K)\n";
        std::cout << "  h_total = " << problem.total_boundary_coefficient() << " W/(m^2*K)\n";
        std::cout << "  T_eff = " << problem.effective_ambient_temperature() << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const TwoDPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        Heat2DSteadyProblem problem(practice_case.config);
        problem.solve();

        if (!problem.save_field_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const std::size_t center_i = problem.nx() / 2;
        const std::size_t center_j = problem.ny() / 2;

        std::cout << "  dx = " << problem.dx() << " m\n";
        std::cout << "  dy = " << problem.dy() << " m\n";
        std::cout << "  iterations = " << problem.iterations() << '\n';
        std::cout << "  final residual = " << problem.final_residual() << '\n';
        std::cout << "  center temperature = " << problem.temperature(center_i, center_j) << " K\n";
        std::cout << "  min temperature = " << problem.min_temperature() << " K\n";
        std::cout << "  max temperature = " << problem.max_temperature() << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const AdvectionDiffusionPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        AdvectionDiffusion1DProblem problem(practice_case.config);
        problem.solve();

        if (!problem.save_profile_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        const auto& temperatures = problem.temperatures();
        std::cout << "  dx = " << problem.node_spacing() << " m\n";
        std::cout << "  velocity u = " << problem.velocity() << " m/s\n";
        std::cout << "  diffusivity alpha = " << problem.diffusivity() << " m^2/s\n";
        std::cout << "  cell Peclet = " << problem.peclet_number_cell() << '\n';
        std::cout << "  domain Peclet = " << problem.peclet_number_domain() << '\n';
        std::cout << "  left boundary temperature  = " << temperatures.front() << " K\n";
        std::cout << "  center temperature         = " << temperatures[temperatures.size() / 2] << " K\n";
        std::cout << "  right boundary temperature = " << temperatures.back() << " K\n";
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const CombustionPracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        Combustion0DProblem problem(practice_case.config);
        problem.run();

        if (!problem.save_history_csv(practice_case.output_file)) {
            std::cout << "  failed to write " << practice_case.output_file << '\n';
            return;
        }

        std::cout << "  initial temperature = " << practice_case.config.initial_temperature << " K\n";
        std::cout << "  peak temperature = " << problem.peak_temperature() << " K\n";
        std::cout << "  final temperature = " << problem.final_temperature() << " K\n";
        std::cout << "  final fuel mass fraction = " << problem.final_fuel_mass_fraction() << '\n';
        std::cout << "  output file: " << practice_case.output_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

void run_case(const Week12PracticeCase& practice_case) {
    std::cout << "\n" << practice_case.name << '\n';

    try {
        Week12Prototype problem(practice_case.config_file);
        problem.run();

        if (!problem.save_profile_csv(practice_case.output_profile_file)) {
            std::cout << "  failed to write " << practice_case.output_profile_file << '\n';
            return;
        }
        if (!problem.save_validation_csv(practice_case.output_validation_file)) {
            std::cout << "  failed to write " << practice_case.output_validation_file << '\n';
            return;
        }
        if (!problem.save_scan_csv(practice_case.output_scan_file)) {
            std::cout << "  failed to write " << practice_case.output_scan_file << '\n';
            return;
        }

        std::cout << "  config file = " << practice_case.config_file << '\n';
        std::cout << "  base stability ratio = " << problem.base_stability_ratio() << '\n';
        std::cout << "  center temperature = " << problem.base_center_temperature() << " K\n";
        std::cout << "  RMSE to steady reference = " << problem.rmse_to_steady() << " K\n";
        std::cout << "  max abs error to steady = " << problem.max_abs_error_to_steady() << " K\n";
        std::cout << "  output profile file: " << practice_case.output_profile_file << '\n';
        std::cout << "  output validation file: " << practice_case.output_validation_file << '\n';
        std::cout << "  output scan file: " << practice_case.output_scan_file << '\n';
    } catch (const std::exception& error) {
        std::cout << "  simulation stopped with error: " << error.what() << '\n';
    }
}

}  // namespace

int main() {
    try {
        std::cout << "Week 3 hands-on practice: multi-layer steady-state conduction\n";
        std::cout << "Week 4 hands-on practice: transient conduction snapshots\n";
        std::cout << "Week 5 hands-on practice: stability and grid sensitivity\n";
        std::cout << "Week 6 hands-on practice: implicit transient solver\n";
        std::cout << "Week 7 hands-on practice: conduction with convection boundary\n";
        std::cout << "Week 8 hands-on practice: 2D steady heat conduction\n";
        std::cout << "Week 9 hands-on practice: modular 2D solver architecture\n";
        std::cout << "Week 10 hands-on practice: 1D advection-diffusion\n";
        std::cout << "Week 11 hands-on practice: minimal combustion model\n";
        std::cout << "Week 12 hands-on practice: first mini simulation prototype\n";
        std::cout << "Each case writes a CSV file that you can plot later.\n";

        run_case(make_week3_baseline_case());
        run_case(make_week3_thicker_insulation_case());
        run_case(make_week3_three_layer_case());

        run_case(make_week4_early_case());
        run_case(make_week4_middle_case());
        run_case(make_week4_late_case());

        run_case(make_week5_coarse_case());
        run_case(make_week5_fine_case());
        run_case(make_week5_unstable_case());

        run_case(make_week6_large_dt_case());
        run_case(make_week6_very_large_dt_case());
        run_case(make_week6_fine_dt_case());

        run_case(make_week7_baseline_case());
        run_case(make_week7_strong_convection_case());
        run_case(make_week7_weak_convection_case());

        run_case(make_week8_baseline_case());
        run_case(make_week8_local_heating_case());
        run_case(make_week8_heating_cooling_case());

        run_case(make_week10_pure_diffusion_case());
        run_case(make_week10_moderate_advection_case());
        run_case(make_week10_strong_advection_case());

        run_case(make_week11_no_ignition_case());
        run_case(make_week11_moderate_ignition_case());
        run_case(make_week11_strong_ignition_case());

        run_case(make_week12_prototype_case());

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
