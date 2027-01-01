
cmake_minimum_required(VERSION 3.16)

project(VirtualElectricVehicleSimulation
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main server executable
add_executable(vehicle_server
    main.cpp
    Communication/tcp_server.cpp
    Communication/command_parser.cpp
    System/system_controller.cpp
    Vehicle/vehicle.cpp
    Vehicle/Battery/battery.cpp
    Vehicle/Motor/motor.cpp
    Simulation/vehicle_simulator.cpp
)

target_include_directories(vehicle_server PRIVATE
    Communication
    System
    Vehicle
    Simulation
)

target_compile_options(vehicle_server PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
