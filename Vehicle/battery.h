#pragma once

class Battery {
private:
    // Battery specifications
    const double capacity;                  // kWh
    const double nominalVoltage;            // V
    const double maxVoltage;                // V
    const double minVoltage;                // V
    const double maxDischargeCurrent;       // A
    const double maxChargeCurrent;          // A

    // Dynamic state
    double stateOfCharge;                   // %
    double voltage;                         // V
    double current;                         // A
    double power;                           // kW
    double temperature;                     // °C
    double energyConsumed;                  // kWh

    // Internal calculations
    void updateVoltage();
    void updatePower();

public:
    Battery(
        double capacity,
        double nominalVoltage,
        double maxVoltage,
        double minVoltage,
        double maxDischargeCurrent,
        double maxChargeCurrent,
        double initialSoC,
        double initialTemperature
    );

    // Battery operations
    void charge(double current, double deltaTime);
    void discharge(double current, double deltaTime);

    // Getters
    double getCapacity() const { return capacity; }
    double getNominalVoltage() const { return nominalVoltage; }
    double getMaxVoltage() const { return maxVoltage; }
    double getMinVoltage() const { return minVoltage; }

    double getMaxDischargeCurrent() const { return maxDischargeCurrent; }

    double getMaxChargeCurrent() const { return maxChargeCurrent;}

    double getStateOfCharge() const { return stateOfCharge; }
    double getVoltage() const { return voltage; }
    double getCurrent() const { return current; }
    double getPower() const { return power; }
    double getTemperature() const { return temperature; }
    double getEnergyConsumed() const { return energyConsumed; }
};