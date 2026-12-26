
#include "vehicle.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// ==================== Physical Constants ====================

namespace {
    constexpr double GRAVITY = 9.81;                    // m/s²
    constexpr double AIR_DENSITY = 1.225;               // kg/m³

    constexpr double ROLLING_RESISTANCE_COEFF = 0.012;
    constexpr double DRAG_COEFF = 0.28;
    constexpr double FRONTAL_AREA = 2.2;                // m²

    constexpr double KMH_TO_MPS = 1.0 / 3.6;
    constexpr double MPS_TO_KMH = 3.6;

    constexpr double EPSILON = 1e-9;
}

// ==================== Constructor ====================

Vehicle::Vehicle(
    const std::string& brand,
    const std::string& model,
    const std::string& color,
    const std::string& vin,
    unsigned int year,
    const std::string& registrationNumber,
    double mass,
    double maxSpeed,
    double maxAcceleration,
    double maxBrakingDeceleration,
    double batteryCapacity
)
    : brand(brand),
      model(model),
      color(color),
      vin(vin),
      year(year),
      registrationNumber(registrationNumber),
      mass(mass),
      maxSpeed(maxSpeed),
      maxAcceleration(maxAcceleration),
      maxBrakingDeceleration(maxBrakingDeceleration),
      batteryCapacity(batteryCapacity),
      speed(0.0),
      acceleration(0.0),
      tripDistance(0.0),
      maxSpeedReached(0.0),
      acceleratorPedal(0.0),
      brakePedal(0.0),
      isRunning(false)
{
    // Identity validation
    if (brand.empty() || model.empty() || color.empty()) {
        throw std::invalid_argument(
            "Brand, model and color cannot be empty."
        );
    }

    if (vin.length() != 17) {
        throw std::invalid_argument(
            "VIN must contain exactly 17 characters."
        );
    }

    if (year < 1886) {
        throw std::invalid_argument(
            "Invalid vehicle manufacturing year."
        );
    }

    // Technical specification validation
    if (!std::isfinite(mass) || mass <= 0.0 ||
        !std::isfinite(maxSpeed) || maxSpeed <= 0.0 ||
        !std::isfinite(maxAcceleration) || maxAcceleration <= 0.0 ||
        !std::isfinite(maxBrakingDeceleration) ||
        maxBrakingDeceleration <= 0.0 ||
        !std::isfinite(batteryCapacity) || batteryCapacity <= 0.0) {

        throw std::invalid_argument(
            "Invalid vehicle technical specifications."
        );
    }

    if (registrationNumber.empty()) {
        throw std::invalid_argument(
            "Registration number cannot be empty."
        );
    }
}

// ==================== Vehicle Operations ====================

void Vehicle::start() {
    isRunning = true;
}

void Vehicle::stop() {
    // A vehicle must be stationary before shutdown.
    if (speed > EPSILON) {
        throw std::logic_error(
            "Vehicle must be stationary before shutdown."
        );
    }

    isRunning = false;

    acceleratorPedal = 0.0;
    brakePedal = 0.0;
    acceleration = 0.0;
    speed = 0.0;
}

void Vehicle::setAccelerator(double percentage) {
    if (!std::isfinite(percentage) ||
        percentage < 0.0 || percentage > 100.0) {

        throw std::out_of_range(
            "Accelerator percentage must be between 0 and 100."
        );
    }

    acceleratorPedal = isRunning ? percentage : 0.0;
}

void Vehicle::setBrake(double percentage) {
    if (!std::isfinite(percentage) ||
        percentage < 0.0 || percentage > 100.0) {

        throw std::out_of_range(
            "Brake percentage must be between 0 and 100."
        );
    }

    brakePedal = isRunning ? percentage : 0.0;
}

// ==================== Resistance Calculations ====================

double Vehicle::calculateRollingResistance() const {
    return ROLLING_RESISTANCE_COEFF * mass * GRAVITY;
}

double Vehicle::calculateAerodynamicDrag() const {
    const double velocity = speed * KMH_TO_MPS;

    return 0.5 * AIR_DENSITY * DRAG_COEFF *
           FRONTAL_AREA * velocity * velocity;
}

// ==================== Vehicle Dynamics ====================

void Vehicle::update(double deltaTime) {
    if (!std::isfinite(deltaTime) || deltaTime <= 0.0) {
        throw std::invalid_argument(
            "deltaTime must be a positive finite value."
        );
    }

    if (!isRunning) {
        return;
    }

    // Convert current speed to m/s for physics calculations.
    const double oldSpeed = speed * KMH_TO_MPS;
    const double maximumSpeed = maxSpeed * KMH_TO_MPS;

    // Calculate motor acceleration in m/s².
    double motorAcceleration = 0.0;

    // Braking takes priority over acceleration.
    if (brakePedal <= 0.0) {
        motorAcceleration =
            maxAcceleration * KMH_TO_MPS *
            (acceleratorPedal / 100.0);
    }

    // Calculate braking deceleration in m/s².
    const double brakingAcceleration =
        maxBrakingDeceleration * KMH_TO_MPS *
        (brakePedal / 100.0);

    // Calculate resistance forces.
    const double rollingResistance =
        calculateRollingResistance();

    const double aerodynamicDrag =
        calculateAerodynamicDrag();

    const double resistanceAcceleration =
        (rollingResistance + aerodynamicDrag) / mass;

    // At rest, prevent resistance from causing reverse movement.
    double netAcceleration = 0.0;

    if (oldSpeed > EPSILON) {
        netAcceleration =
            motorAcceleration -
            brakingAcceleration -
            resistanceAcceleration;
    }
    else {
        // At rest, rolling resistance must be overcome
        // before the vehicle starts moving.
        if (motorAcceleration > resistanceAcceleration &&
            brakePedal <= 0.0) {

            netAcceleration =
                motorAcceleration - resistanceAcceleration;
        }
    }

    // Determine the speed after the full time interval.
    double newSpeed =
        oldSpeed + netAcceleration * deltaTime;

    double actualTime = deltaTime;

    // ==================== Stopping Boundary ====================

    if (netAcceleration < 0.0 && newSpeed <= 0.0) {
        actualTime = oldSpeed / (-netAcceleration);
        newSpeed = 0.0;
        netAcceleration = 0.0;
    }

    // ==================== Maximum Speed Boundary ====================

    else if (netAcceleration > 0.0 &&
             newSpeed >= maximumSpeed) {

        actualTime =
            (maximumSpeed - oldSpeed) / netAcceleration;

        newSpeed = maximumSpeed;
        netAcceleration = 0.0;
    }

    // ==================== Distance Calculation ====================

    // Distance during acceleration/deceleration.
    // Average velocity is converted to m/s already.
    tripDistance += ((oldSpeed + newSpeed) / 2.0) * actualTime;

    // If maximum speed was reached early,
    // continue moving at the speed limit.
    if (newSpeed >= maximumSpeed &&
        actualTime < deltaTime) {

        tripDistance += maximumSpeed * (deltaTime - actualTime);
    }

    // ==================== Update Vehicle State ====================

    speed = newSpeed * MPS_TO_KMH;

    acceleration = netAcceleration * MPS_TO_KMH;

    maxSpeedReached =
        std::max(maxSpeedReached, speed);

    // Clear acceleration when the vehicle is stationary.
    if (speed <= EPSILON) {
        speed = 0.0;
        acceleration = 0.0;
    }
}
