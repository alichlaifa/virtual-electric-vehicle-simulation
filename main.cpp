
//#include "tcp_server.h"
#include <iostream>
#include "vehicle.h"

#define PORT 8080

int main() {
    // TcpServer server;
    // if (!server.start(PORT))
    //     return 1;

    // while (true) {
    //     if (!server.acceptClient())
    //         break;
    // }  
    
    Vehicle car(
        "Tesla", "Model 3", "Red",
        "5YJ3E1EA1KF000001",
        2025, "123-TUN-456",
        1800.0, 225.0, 14.4, 36.0, 60.0
    );

    car.start();

    car.setAccelerator(50.0);

    for (int i = 0; i < 10; ++i) {
        car.update(0.1);

        std::cout << "Speed: " << car.getSpeed()
                << " km/h | Distance: " << car.getDistance()
                << " m\n";
    }

    return 0;
}
