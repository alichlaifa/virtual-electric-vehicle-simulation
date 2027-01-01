#pragma once

class Motor {
private:
    // ==================== Motor Specifications ====================
    const double maxTorque;     // Nm
    const double maxPower;      // kW
    const double maxRPM;        // rpm

    // Calculated specification
    const double baseRPM;       // rpm

    // ==================== Dynamic State ====================
    double currentRPM;
    double currentTorque;
    double currentEfficiency;   // %

    double mechanicalPower;     // kW
    double electricalPower;     // kW

    // ==================== Internal Calculations ====================
    double calculateMaximumTorque(double rpm) const;

    double calculateEfficiency(
        double rpm,
        double torque
    ) const;

    void updatePower();

public:
    enum class OperatingMode {
        Stopped,
        Motoring,
        Regenerating
    };

    OperatingMode operatingMode;

    Motor(
        double maxTorque,
        double maxPower,
        double maxRPM
    );

    void update(double requestedRPM, double requestedTorque);

    // ==================== Getters ====================
    double getMaxTorque() const { return maxTorque; }
    double getMaxPower() const { return maxPower; }
    double getMaxRPM() const { return maxRPM; }
    double getBaseRPM() const { return baseRPM; }

    double getCurrentRPM() const { return currentRPM; }
    double getCurrentTorque() const { return currentTorque; }
    double getCurrentEfficiency() const { return currentEfficiency; }

    double getMechanicalPower() const { return mechanicalPower; }
    double getElectricalPower() const { return electricalPower; }
    OperatingMode getOperatingMode() const { return operatingMode; }
};