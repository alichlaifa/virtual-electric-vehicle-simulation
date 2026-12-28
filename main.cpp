#include <iostream>
#include <iostream>
#include <iomanip>
#include <stdexcept>

#include "vehicle.h"
#include "vehicle_simulator.h"
#include "tcp_server.h"
#include "battery.h"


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
    testInvalidDischargeCurrent();
    testInvalidChargeCurrent();
    testNegativeCurrent();
    testInvalidDeltaTime();

    testFullyDischargedBattery();
    testFullyChargedBattery();

    testPartialDischarge();
    testPartialCharge();
    

    return 0;
}
