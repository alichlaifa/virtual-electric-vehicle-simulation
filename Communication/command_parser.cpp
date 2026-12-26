#include "command_parser.h"

#include <sstream>
#include <iomanip>

CommandParser::CommandParser(VehicleSimulator& simulator)
    : vehicleSimulator(simulator)
{
}

CommandParser::Command
CommandParser::parseCommand(const std::string& command) const
{
    if (command == "PING")
        return Command::PING;

    if (command == "GET_HOST_INFO")
        return Command::GET_HOST_INFO;

    if (command == "GET_VEHICLE_STATUS")
        return Command::GET_VEHICLE_STATUS;

    return Command::UNKNOWN;
}

bool CommandParser::executeCommand(
    const std::string& command,
    std::string& response
) const {

    switch (parseCommand(command)) {

        case Command::PING:
            response = "PONG";
            return true;

        case Command::GET_HOST_INFO:
            response = systemController.getSystemInfo();
            return true;

        case Command::GET_VEHICLE_STATUS: {
            VehicleStatus status = vehicleSimulator.getStatus();

            std::ostringstream stream;
            stream << std::fixed << std::setprecision(2);

            stream << "BRAND=" << status.brand << '\n';
            stream << "MODEL=" << status.model << '\n';
            stream << "VIN=" << status.vin << '\n';
            stream << "YEAR=" << status.year << '\n';
            stream << "SPEED=" << status.speed << '\n';
            stream << "ACCELERATION=" << status.acceleration << '\n';
            stream << "DISTANCE=" << status.distance << '\n';
            stream << "MAX_SPEED_REACHED="
                   << status.maxSpeedReached << '\n';
            stream << "VEHICLE_RUNNING="
                   << (status.isRunning ? 1 : 0);

            response = stream.str();
            return true;
        }

        default:
            response = "UNKNOWN_COMMAND";
            return false;
    }
}