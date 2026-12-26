#pragma once

#include <string>

#include "system_controller.h"
#include "vehicle_simulator.h"

class CommandParser {
private:
    SystemController systemController;
    VehicleSimulator& vehicleSimulator;

    enum class Command {
        PING,
        GET_HOST_INFO,
        GET_VEHICLE_STATUS,
        UNKNOWN
    };

    Command parseCommand(const std::string& command) const;

public:
    explicit CommandParser(VehicleSimulator& simulator);

    bool executeCommand(
        const std::string& command,
        std::string& response
    ) const;
};