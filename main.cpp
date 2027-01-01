#include <iostream>
#include <iostream>
#include <iomanip>
#include <stdexcept>

#include "vehicle.h"
#include "vehicle_simulator.h"
#include "tcp_server.h"
#include "Battery/battery.h"
#include "Vehicle/Motor/motor.h"


#define PORT 8080

void displayBatteryStatus(const Battery& battery)
{
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "SoC:             "
              << battery.getStateOfCharge() << " %\n";

    std::cout << "Voltage:         "
              << battery.getVoltage() << " V\n";

    std::cout << "Current:         "
              << battery.getCurrent() << " A\n";

    std::cout << "Power:           "
              << battery.getPower() << " kW\n";

    std::cout << "Temperature:     "
              << battery.getTemperature() << " C\n";

    std::cout << "Energy consumed: "
              << battery.getEnergyConsumed() << " kWh\n";
}

void testInvalidDischargeCurrent()
{
    std::cout << "\n========== TEST: INVALID DISCHARGE CURRENT ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 100.0, 25.0);

    try {
        battery.discharge(250.0, 10.0);
        std::cout << "FAILED: Expected std::out_of_range\n";
    }
    catch (const std::out_of_range& error) {
        std::cout << "PASSED: " << error.what() << '\n';
    }
}

void testInvalidChargeCurrent()
{
    std::cout << "\n========== TEST: INVALID CHARGE CURRENT ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 50.0, 25.0);

    try {
        battery.charge(150.0, 10.0);
        std::cout << "FAILED: Expected std::out_of_range\n";
    }
    catch (const std::out_of_range& error) {
        std::cout << "PASSED: " << error.what() << '\n';
    }
}

void testNegativeCurrent()
{
    std::cout << "\n========== TEST: NEGATIVE CURRENT ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 50.0, 25.0);

    try {
        battery.discharge(-10.0, 10.0);
        std::cout << "FAILED: Expected std::out_of_range\n";
    }
    catch (const std::out_of_range& error) {
        std::cout << "PASSED: " << error.what() << '\n';
    }
}

void testInvalidDeltaTime()
{
    std::cout << "\n========== TEST: INVALID DELTA TIME ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 50.0, 25.0);

    try {
        battery.charge(10.0, -5.0);
        std::cout << "FAILED: Expected std::invalid_argument\n";
    }
    catch (const std::invalid_argument& error) {
        std::cout << "PASSED: " << error.what() << '\n';
    }
}

void testFullyDischargedBattery()
{
    std::cout << "\n========== TEST: EMPTY BATTERY ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 100.0, 25.0);

    battery.discharge(200.0, 36000.0);

    displayBatteryStatus(battery);

    if (battery.getStateOfCharge() == 0.0) {
        std::cout << "PASSED: Battery reached 0% SoC\n";
    } else {
        std::cout << "FAILED: Battery did not reach 0% SoC\n";
    }
}

void testFullyChargedBattery()
{
    std::cout << "\n========== TEST: FULLY CHARGED BATTERY ==========\n";

    Battery battery(60.0, 400.0, 440.0, 320.0,
                    200.0, 100.0, 50.0, 25.0);

    battery.charge(100.0, 36000.0);

    displayBatteryStatus(battery);

    if (battery.getStateOfCharge() == 100.0) {
        std::cout << "PASSED: Battery reached 100% SoC\n";
    } else {
        std::cout << "FAILED: Battery did not reach 100% SoC\n";
    }
}

void testPartialDischarge()
{
    std::cout << "\n========== TEST: PARTIAL DISCHARGE ==========\n";

    Battery battery(
        60.0, 400.0, 440.0, 320.0,
        200.0, 100.0, 1.0, 25.0
    );

    battery.discharge(50.0, 600.0);

    displayBatteryStatus(battery);

    if (battery.getStateOfCharge() == 0.0 &&
        battery.getCurrent() > 0.0 &&
        battery.getPower() > 0.0) {
        std::cout << "PASSED: Average discharge current and power are correct.\n";
    } else {
        std::cout << "FAILED: Partial discharge behavior is incorrect.\n";
    }
}

void testPartialCharge()
{
    std::cout << "\n========== TEST: PARTIAL CHARGE ==========\n";

    Battery battery(
        60.0, 400.0, 440.0, 320.0,
        200.0, 100.0, 99.0, 25.0
    );

    battery.charge(50.0, 600.0);

    displayBatteryStatus(battery);

    if (battery.getStateOfCharge() == 100.0 &&
        battery.getCurrent() < 0.0 &&
        battery.getPower() < 0.0) {
        std::cout << "PASSED: Average charging current and power are correct.\n";
    } else {
        std::cout << "FAILED: Partial charge behavior is incorrect.\n";
    }
}

void testMotor()
{
    std::cout << "\n========== MOTOR TESTS ==========\n";

    Motor motor(250.0, 100.0, 12000.0);

    std::cout << std::fixed << std::setprecision(2);

    // ==================== Motor Specifications ====================

    std::cout << "\n========== MOTOR SPECIFICATIONS ==========\n";

    std::cout << "Maximum torque: " << motor.getMaxTorque() << " Nm\n";
    std::cout << "Maximum power:  " << motor.getMaxPower() << " kW\n";
    std::cout << "Maximum RPM:    " << motor.getMaxRPM() << " rpm\n";
    std::cout << "Base RPM:       " << motor.getBaseRPM() << " rpm\n";


    // ==================== Test 1: Low Speed ====================

    std::cout << "\n========== TEST 1: LOW SPEED ==========\n";

    motor.update(2000.0, 250.0);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 2: Medium Speed ====================

    std::cout << "\n========== TEST 2: MEDIUM SPEED ==========\n";

    motor.update(6000.0, 250.0);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 3: High Speed ====================

    std::cout << "\n========== TEST 3: HIGH SPEED ==========\n";

    motor.update(12000.0, 250.0);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 4: Partial Load ====================

    std::cout << "\n========== TEST 4: PARTIAL LOAD ==========\n";

    const double availableTorque = 100000.0 /
        (6000.0 * 2.0 * 3.14159265358979323846 / 60.0);

    motor.update(6000.0, availableTorque * 0.5);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 5: Zero Torque ====================

    std::cout << "\n========== TEST 5: ZERO TORQUE ==========\n";

    motor.update(6000.0, 0.0);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 6: Stopped Motor ====================

    std::cout << "\n========== TEST 6: STOPPED MOTOR ==========\n";

    motor.update(0.0, 0.0);

    std::cout << "RPM:             " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:          " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:      " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power:" << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power:" << motor.getElectricalPower() << " kW\n";


    // ==================== Test 7: RPM Limitation ====================

    std::cout << "\n========== TEST 7: RPM LIMITATION ==========\n";

    motor.update(15000.0, 250.0);

    std::cout << "Requested RPM: 15000\n";
    std::cout << "Actual RPM:    " << motor.getCurrentRPM() << '\n';
    std::cout << "Actual torque: " << motor.getCurrentTorque() << " Nm\n";


    // ==================== Test 8: Torque Limitation ====================

    std::cout << "\n========== TEST 8: TORQUE LIMITATION ==========\n";

    motor.update(2000.0, 400.0);

    std::cout << "Requested torque: 400 Nm\n";
    std::cout << "Actual torque:    " << motor.getCurrentTorque() << " Nm\n";


    // ==================== Test 9: Invalid Inputs ====================

    std::cout << "\n========== TEST 9: INVALID INPUTS ==========\n";

    try {
        motor.update(-100.0, 100.0);
        std::cout << "FAILED: Negative RPM accepted!\n";
    }
    catch (const std::invalid_argument&) {
        std::cout << "PASSED: Negative RPM rejected.\n";
    }

    try {
        motor.update(2000.0, -50.0);

        if (motor.getCurrentTorque() < 0.0 &&
            motor.getOperatingMode() == Motor::OperatingMode::Regenerating) {
            std::cout << "PASSED: Negative torque accepted for regeneration.\n";
        }
        else {
            std::cout << "FAILED: Regeneration mode incorrect!\n";
        }
    }
    catch (...) {
        std::cout << "FAILED: Negative torque unexpectedly rejected!\n";
    }

    try {
        Motor invalidMotor(0.0, 100.0, 12000.0);
        std::cout << "FAILED: Zero maximum torque accepted!\n";
    }
    catch (const std::invalid_argument&) {
        std::cout << "PASSED: Zero maximum torque rejected.\n";
    }

    try {
        Motor invalidMotor(250.0, 100.0, 3000.0);
        std::cout << "FAILED: Invalid base RPM accepted!\n";
    }
    catch (const std::invalid_argument&) {
        std::cout << "PASSED: Invalid base RPM configuration rejected.\n";
    }

    std::cout << "\n========== MOTOR REGENERATION TESTS ==========\n";

    std::cout << std::fixed << std::setprecision(2);

    // ==================== TEST 1: Motoring ====================

    std::cout << "\n========== TEST 1: MOTORING ==========\n";

    motor.update(6000.0, 100.0);

    std::cout << "RPM:              " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:           " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:       " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power: " << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power: " << motor.getElectricalPower() << " kW\n";
    std::cout << "Mode:             Motoring\n";


    // ==================== TEST 2: Regenerative Braking ====================

    std::cout << "\n========== TEST 2: REGENERATIVE BRAKING ==========\n";

    motor.update(6000.0, -100.0);

    std::cout << "RPM:              " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:           " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:       " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power: " << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power: " << motor.getElectricalPower() << " kW\n";

    std::cout << "Mode:             ";

    if (motor.getOperatingMode() == Motor::OperatingMode::Regenerating) {
        std::cout << "Regenerating\n";
    }


    // ==================== TEST 3: Zero RPM ====================

    std::cout << "\n========== TEST 3: ZERO RPM ==========\n";

    motor.update(0.0, -100.0);

    std::cout << "RPM:              " << motor.getCurrentRPM() << '\n';
    std::cout << "Torque:           " << motor.getCurrentTorque() << " Nm\n";
    std::cout << "Efficiency:       " << motor.getCurrentEfficiency() << " %\n";
    std::cout << "Mechanical power: " << motor.getMechanicalPower() << " kW\n";
    std::cout << "Electrical power: " << motor.getElectricalPower() << " kW\n";

    std::cout << "Mode:             "
              << (motor.getOperatingMode() == Motor::OperatingMode::Stopped
                      ? "Stopped\n" : "Incorrect\n");


    // ==================== TEST 4: Regeneration Torque Limitation ====================

    std::cout << "\n========== TEST 4: REGENERATION TORQUE LIMIT ==========\n";

    motor.update(6000.0, -300.0);

    std::cout << "Requested torque: -300 Nm\n";
    std::cout << "Actual torque:    "
              << motor.getCurrentTorque() << " Nm\n";

    std::cout << "Mode:             "
              << (motor.getOperatingMode() == Motor::OperatingMode::Regenerating
                      ? "Regenerating\n" : "Incorrect\n");


    // ==================== TEST 5: Invalid RPM ====================

    std::cout << "\n========== TEST 5: INVALID INPUT ==========\n";

    try {
        motor.update(-100.0, -50.0);
        std::cout << "FAILED: Negative RPM accepted!\n";
    }
    catch (const std::invalid_argument&) {
        std::cout << "PASSED: Negative RPM rejected.\n";
    }

    std::cout << "\n========== MOTOR TESTS COMPLETED ==========\n";
}

int main() {
    // TcpServer server;
    // if (!server.start(PORT))
    //     return 1;

    // while (true) {
    //     if (!server.acceptClient())
    //         break;
    // }  
    
    /* --------------------- Vehicle Test ------------------------- */

    // Vehicle tesla(
    //     "Tesla",
    //     "Model 3",
    //     "White",
    //     "5YJ3E1EA7KF000001",
    //     2024,
    //     "123-TUN-456",
    //     1800.0,
    //     225.0,
    //     14.4,
    //     30.0,
    //     75.0
    // );

    // // Simulator refers to the existing vehicle.
    // VehicleSimulator simulator(tesla);

    // // TCP server refers to the existing simulator.
    // TcpServer server(simulator);

    // tesla.start();
    // simulator.setAccelerator(50.0);

    // simulator.start();

    // if (!server.start(8080)) {
    //     simulator.stop();
    //     return 1;
    // }

    // // Accept clients sequentially.
    // while (server.acceptClient()) {
    //     std::cout << "Ready for another client.\n";
    // }

    // server.stop();
    // simulator.stop();

    /* --------------------- Battery Test ------------------------- */
    // testInvalidDischargeCurrent();
    // testInvalidChargeCurrent();
    // testNegativeCurrent();
    // testInvalidDeltaTime();

    // testFullyDischargedBattery();
    // testFullyChargedBattery();

    // testPartialDischarge();
    // testPartialCharge();
    

    /* --------------------- Motor Test ------------------------- */
    testMotor();

    return 0;
}
