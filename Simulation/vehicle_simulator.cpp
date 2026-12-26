
#include "vehicle_simulator.h"

#include <exception>

// Simulation frequency: 100 Hz (one update every 10 ms)
namespace {
    constexpr std::chrono::milliseconds SIMULATION_PERIOD{10};
}

VehicleSimulator::VehicleSimulator(Vehicle& vehicle)
    : vehicle(vehicle)
{
}

VehicleSimulator::~VehicleSimulator()
{
    stop();
}

void VehicleSimulator::start()
{
    std::lock_guard<std::mutex> lifecycleLock(lifecycleMutex);

    // Do not start another thread if one is already joinable.
    if (simulationThread.joinable()) {
        return;
    }

    // Reset the stop flag using its protecting mutex.
    {
        std::lock_guard<std::mutex> waitLock(waitMutex);
        stopRequested = false;
    }

    // Clear any previous simulation error.
    {
        std::lock_guard<std::mutex> errorLock(errorMutex);
        simulationError.clear();
    }

    simulationThread = std::thread(
        &VehicleSimulator::simulationLoop, this
    );
}

void VehicleSimulator::stop()
{
    std::lock_guard<std::mutex> lifecycleLock(lifecycleMutex);

    if (!simulationThread.joinable()) {
        return;
    }

    // Request the simulation thread to stop.
    {
        std::lock_guard<std::mutex> waitLock(waitMutex);
        stopRequested = true;
    }

    // Wake the thread if it is waiting.
    stopCondition.notify_all();

    // Wait for the thread to finish.
    simulationThread.join();
}

void VehicleSimulator::simulationLoop()
{
    using Clock = std::chrono::steady_clock;

    try {
        auto previousTime = Clock::now();
        auto nextUpdate = previousTime + SIMULATION_PERIOD;

        while (true) {

            // Wait until the next update or a stop request.
            {
                std::unique_lock<std::mutex> lock(waitMutex);

                stopCondition.wait_until(
                    lock,
                    nextUpdate,
                    [this]() {
                        return stopRequested;
                    }
                );

                if (stopRequested) {
                    break;
                }
            }

            const auto currentTime = Clock::now();

            const double deltaTime =
                std::chrono::duration<double>(
                    currentTime - previousTime
                ).count();

            previousTime = currentTime;

            // Protect vehicle data during the physics update.
            {
                std::lock_guard<std::mutex> lock(vehicleMutex);

                vehicle.update(deltaTime);
            }

            nextUpdate += SIMULATION_PERIOD;

            // Avoid repeated catch-up updates if the loop falls behind.
            const auto now = Clock::now();

            if (now >= nextUpdate) {
                nextUpdate = now + SIMULATION_PERIOD;
            }
        }
    }
    catch (const std::exception& error) {

        // Save the error for the main application.
        {
            std::lock_guard<std::mutex> lock(errorMutex);
            simulationError = error.what();
        }

        // Stop the simulation safely.
        {
            std::lock_guard<std::mutex> lock(waitMutex);
            stopRequested = true;
        }

        stopCondition.notify_all();
    }
    catch (...) {

        {
            std::lock_guard<std::mutex> lock(errorMutex);
            simulationError = "Unknown simulation error.";
        }

        {
            std::lock_guard<std::mutex> lock(waitMutex);
            stopRequested = true;
        }

        stopCondition.notify_all();
    }
}

void VehicleSimulator::setAccelerator(double percentage)
{
    std::lock_guard<std::mutex> lock(vehicleMutex);

    vehicle.setAccelerator(percentage);
}

void VehicleSimulator::setBrake(double percentage)
{
    std::lock_guard<std::mutex> lock(vehicleMutex);

    vehicle.setBrake(percentage);
}

VehicleStatus VehicleSimulator::getStatus() const
{
    std::lock_guard<std::mutex> lock(vehicleMutex);

    return {
        // Identity
        vehicle.getBrand(),
        vehicle.getModel(),
        vehicle.getColor(),
        vehicle.getVin(),
        vehicle.getYear(),
        vehicle.getRegistrationNumber(),

        // Technical specifications
        vehicle.getMass(),
        vehicle.getMaxSpeed(),
        vehicle.getBatteryCapacity(),

        // Dynamic state
        vehicle.getSpeed(),
        vehicle.getAcceleration(),
        vehicle.getDistance(),
        vehicle.getMaxSpeedReached(),
        vehicle.getAcceleratorPedal(),
        vehicle.getBrakePedal(),
        vehicle.getIsRunning()
    };
}

std::string VehicleSimulator::getSimulationError() const
{
    std::lock_guard<std::mutex> lock(errorMutex);

    return simulationError;
}
