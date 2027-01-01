
#include "battery.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// ==================== Battery Model Constants ====================

namespace {
    constexpr double CHARGE_EFFICIENCY = 0.95;
    constexpr double DISCHARGE_EFFICIENCY = 0.98;
}

// ==================== Constructor ====================

Battery::Battery(
    double capacity,
    double nominalVoltage,
    double maxVoltage,
    double minVoltage,
    double maxDischargeCurrent,
    double maxChargeCurrent,
    double initialSoC,
    double initialTemperature
)
    : capacity(capacity),
      nominalVoltage(nominalVoltage),
      maxVoltage(maxVoltage),
      minVoltage(minVoltage),
      maxDischargeCurrent(maxDischargeCurrent),
      maxChargeCurrent(maxChargeCurrent),
      stateOfCharge(initialSoC),
      voltage(0.0),
      current(0.0),
      power(0.0),
      temperature(initialTemperature),
      energyConsumed(0.0)
{
    // Validate battery specifications.
    if (!std::isfinite(capacity) || capacity <= 0.0 ||
        !std::isfinite(nominalVoltage) || nominalVoltage <= 0.0 ||
        !std::isfinite(maxVoltage) || maxVoltage <= 0.0 ||
        !std::isfinite(minVoltage) || minVoltage <= 0.0 ||
        !std::isfinite(maxDischargeCurrent) ||
        maxDischargeCurrent <= 0.0 ||
        !std::isfinite(maxChargeCurrent) ||
        maxChargeCurrent <= 0.0) {

        throw std::invalid_argument(
            "Invalid battery specifications."
        );
    }

    if (minVoltage >= nominalVoltage ||
        nominalVoltage >= maxVoltage) {

        throw std::invalid_argument(
            "Battery voltage limits are inconsistent."
        );
    }

    // Validate initial state.
    if (!std::isfinite(initialSoC) ||
        initialSoC < 0.0 || initialSoC > 100.0) {

        throw std::invalid_argument(
            "Initial SoC must be between 0 and 100."
        );
    }

    if (!std::isfinite(initialTemperature)) {
        throw std::invalid_argument(
            "Initial temperature must be finite."
        );
    }

    updateVoltage();
    updatePower();
}

// ==================== Internal Calculations ====================

void Battery::updateVoltage()
{
    voltage = minVoltage +
        (stateOfCharge / 100.0) *
        (maxVoltage - minVoltage);
}

void Battery::updatePower()
{
    // Positive power: discharging.
    // Negative power: charging.
    power = voltage * current / 1000.0;
}

// ==================== Charging ====================

void Battery::charge(double requestedCurrent, double deltaTime)
{
    if (!std::isfinite(requestedCurrent) ||
        requestedCurrent < 0.0 ||
        requestedCurrent > maxChargeCurrent) {
        throw std::out_of_range("Invalid battery charging current.");
    }

    if (!std::isfinite(deltaTime) || deltaTime <= 0.0) {
        throw std::invalid_argument("deltaTime must be positive and finite.");
    }

    if (stateOfCharge >= 100.0 || requestedCurrent == 0.0) {
        current = 0.0;
        power = 0.0;
        return;
    }

    // Keep the voltage at the beginning of this time step.
    const double operatingVoltage = voltage;

    // Energy requested from the external charger.
    const double requestedInputEnergy =
        operatingVoltage * requestedCurrent / 1000.0
        * deltaTime / 3600.0;

    // Energy actually stored after charging losses.
    const double requestedStoredEnergy =
        requestedInputEnergy * CHARGE_EFFICIENCY;

    const double remainingCapacity =
        capacity * (1.0 - stateOfCharge / 100.0);

    const double actualStoredEnergy =
        std::min(requestedStoredEnergy, remainingCapacity);

    // Fraction of the time step during which charging was active.
    const double activeFraction =
        actualStoredEnergy / requestedStoredEnergy;

    // Average current over the complete time step.
    current = -requestedCurrent * activeFraction;

    // Update SoC.
    stateOfCharge += (actualStoredEnergy / capacity) * 100.0;
    stateOfCharge = std::min(stateOfCharge, 100.0);

    // Average power over the complete time step.
    power = operatingVoltage * current / 1000.0;

    updateVoltage();
}

// ==================== Discharging ====================

void Battery::discharge(double requestedCurrent, double deltaTime)
{
    if (!std::isfinite(requestedCurrent) ||
        requestedCurrent < 0.0 ||
        requestedCurrent > maxDischargeCurrent) {
        throw std::out_of_range("Invalid battery discharging current.");
    }

    if (!std::isfinite(deltaTime) || deltaTime <= 0.0) {
        throw std::invalid_argument("deltaTime must be positive and finite.");
    }

    if (stateOfCharge <= 0.0 || requestedCurrent == 0.0) {
        current = 0.0;
        power = 0.0;
        return;
    }

    // Keep the voltage at the beginning of this time step.
    const double operatingVoltage = voltage;

    // Energy requested by the load.
    const double requestedDeliveredEnergy =
        operatingVoltage * requestedCurrent / 1000.0
        * deltaTime / 3600.0;

    // Required energy from the battery, including losses.
    const double requestedStoredEnergy =
        requestedDeliveredEnergy / DISCHARGE_EFFICIENCY;

    const double availableEnergy =
        capacity * stateOfCharge / 100.0;

    const double actualStoredEnergy =
        std::min(requestedStoredEnergy, availableEnergy);

    const double actualDeliveredEnergy =
        actualStoredEnergy * DISCHARGE_EFFICIENCY;

    // Fraction of the time step during which discharge was active.
    const double activeFraction =
        actualStoredEnergy / requestedStoredEnergy;

    // Average current over the complete time step.
    current = requestedCurrent * activeFraction;

    // Track energy delivered to the vehicle.
    energyConsumed += actualDeliveredEnergy;

    // Update SoC.
    stateOfCharge -= (actualStoredEnergy / capacity) * 100.0;
    stateOfCharge = std::max(stateOfCharge, 0.0);

    // Average power over the complete time step.
    power = operatingVoltage * current / 1000.0;

    updateVoltage();
}
