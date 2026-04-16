cmake_minimum_required(VERSION 3.20)

# Define the project and tell CMake we only need C++.
project(heat_transfer_solver VERSION 0.1.0 LANGUAGES CXX)

# Use modern C++17 and keep compiler behavior strict and predictable.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build one executable from three source files.
add_executable(heat_transfer_solver
    src/main.cpp
    src/SteadyState1DProblem.cpp
    src/MultiLayerSteadyStateProblem.cpp
    src/Heat1DProblem.cpp
    src/TridiagonalSolver.cpp
    src/ImplicitHeat1DProblem.cpp
    src/ConvectionBoundarySteady1DProblem.cpp
    src/Heat2DSteadyProblem.cpp
    src/AdvectionDiffusion1DProblem.cpp
    src/Combustion0DProblem.cpp
    src/Week12Prototype.cpp
    src/HeatMaterial.cpp
    src/UniformGrid2D.cpp
    src/DirichletBoundary2D.cpp
    src/GaussSeidel2DSolver.cpp
)

# Header files are under include/.
target_include_directories(heat_transfer_solver PRIVATE include)

if (MSVC)
    target_compile_options(heat_transfer_solver PRIVATE /utf-8)
endif()
