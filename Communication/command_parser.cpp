#include "command_parser.h"

CommandParser::Command
CommandParser::parseCommand(const std::string& command) const {

    if (command == "PING")
        return Command::PING;

    if (command == "GET_INFO")
        return Command::GET_INFO;

    return Command::UNKNOWN;
}

bool CommandParser::executeCommand(const std::string& command, std::string& response) {
    switch (parseCommand(command)) {
        case Command::PING:
            response = "PONG";
            return true;

        case Command::GET_INFO:
            response = systemController.getSystemInfo();
            return true;

        default:
            response = "Unknown command";
            return false;
    }
}
