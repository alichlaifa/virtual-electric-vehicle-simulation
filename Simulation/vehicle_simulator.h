
#pragma once

#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>

#include "vehicle.h"

// A consistent copy of the vehicle's current state.
struct VehicleStatus {
    // Identity
    std::string brand;
    std::string model;
    std::string color;
    std::string vin;
    unsigned int year;
    std::string registrationNumber;

    // Technical specifications
    double mass;
    double maxSpeed;
    double batteryCapacity;

    // Dynamic state
    double speed;
    double acceleration;
    double distance;
    double maxSpeedReached;
    double acceleratorPedal;
    double brakePedal;
    bool isRunning;
};

class VehicleSimulator {
private:
    Vehicle& vehicle;

    std::thread simulationThread;

    mutable std::mutex vehicleMutex;

    std::mutex lifecycleMutex;

    std::mutex waitMutex;
    std::condition_variable stopCondition;
    bool stopRequested{false};

    mutable std::mutex errorMutex;
    std::string simulationError;

    void simulationLoop();

public:
    explicit VehicleSimulator(Vehicle& vehicle);
    ~VehicleSimulator();

    // A simulator must not be copied.
    VehicleSimulator(const VehicleSimulator&) = delete;
    VehicleSimulator& operator=(const VehicleSimulator&) = delete;

    void start();
    void stop();

    // Simulation inputs, initially controlled locally.
    void setAccelerator(double percentage);
    void setBrake(double percentage);

    // Thread-safe snapshot for monitoring.
    VehicleStatus getStatus() const;

    std::string getSimulationError() const;
};
