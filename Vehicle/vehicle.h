
#pragma once

#include <string>

class Vehicle {
private:
    // ==================== Vehicle Identity ====================
    const std::string brand;
    const std::string model;
    const std::string color;
    const std::string vin;
    const unsigned int year;
    std::string registrationNumber;

    // ==================== Technical Specifications ====================
    const double mass;                       // kg
    const double maxSpeed;                   // km/h
    const double maxAcceleration;            // km/h/s
    const double maxBrakingDeceleration;     // km/h/s
    const double batteryCapacity;            // kWh

    // ==================== Dynamic State ====================
    double speed;                  // km/h
    double acceleration;           // km/h/s
    double tripDistance;               // meters
    double maxSpeedReached;        // km/h
    double acceleratorPedal;       // %
    double brakePedal;             // %
    bool isRunning;

    // ==================== Internal Physics ====================
    double calculateRollingResistance() const;
    double calculateAerodynamicDrag() const;

public:
    Vehicle(
        const std::string& brand,
        const std::string& model,
        const std::string& color,
        const std::string& vin,
        const unsigned int year,
        const std::string& registrationNumber,
        double mass,
        double maxSpeed,
        double maxAcceleration,
        double maxBrakingDeceleration,
        double batteryCapacity
    );

    // Vehicle operations
    void start();
    void stop();

    void setAccelerator(double percentage);
    void setBrake(double percentage);

    // Physics update
    void update(double deltaTime);

    // Identity getters
    const std::string& getBrand() const { return brand; }
    const std::string& getModel() const { return model; }
    const std::string& getColor() const { return color; }
    const std::string& getVin() const { return vin; }
    unsigned int getYear() const { return year; }
    const std::string& getRegistrationNumber() const {
        return registrationNumber;
    }

    // Technical specification getters
    double getMass() const { return mass; }
    double getMaxSpeed() const { return maxSpeed; }
    double getMaxAcceleration() const { return maxAcceleration; }
    double getMaxBrakingDeceleration() const {
        return maxBrakingDeceleration;
    }
    double getBatteryCapacity() const { return batteryCapacity; }

    // Dynamic state getters
    double getSpeed() const { return speed; }
    double getAcceleration() const { return acceleration; }
    double getDistance() const { return tripDistance; }
    double getMaxSpeedReached() const { return maxSpeedReached; }
    double getAcceleratorPedal() const { return acceleratorPedal; }
    double getBrakePedal() const { return brakePedal; }
    bool getIsRunning() const { return isRunning; }
};
