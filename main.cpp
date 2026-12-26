
//#include "tcp_server.h"
#include <iostream>

#include "vehicle.h"
#include "vehicle_simulator.h"
#include "tcp_server.h"

#define PORT 8080

int main() {
    // TcpServer server;
    // if (!server.start(PORT))
    //     return 1;

    // while (true) {
    //     if (!server.acceptClient())
    //         break;
    // }  
    
    Vehicle tesla(
        "Tesla",
        "Model 3",
        "White",
        "5YJ3E1EA7KF000001",
        2024,
        "123-TUN-456",
        1800.0,
        225.0,
        14.4,
        30.0,
        75.0
    );

    // Simulator refers to the existing vehicle.
    VehicleSimulator simulator(tesla);

    // TCP server refers to the existing simulator.
    TcpServer server(simulator);

    tesla.start();
    simulator.setAccelerator(50.0);

    simulator.start();

    if (!server.start(8080)) {
        simulator.stop();
        return 1;
    }

    // Accept clients sequentially.
    while (server.acceptClient()) {
        std::cout << "Ready for another client.\n";
    }

    server.stop();
    simulator.stop();

    return 0;
}
