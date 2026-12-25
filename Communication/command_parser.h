#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <iostream>
#include "system_controller.h"

class CommandParser {
private:
    SystemController systemController;
    
    enum class Command {
        PING,
        GET_INFO,
        UNKNOWN
    };

    Command parseCommand(const std::string& command) const;

public:
    CommandParser() = default;

    bool isValidCommand(const std::string& command) const;
    bool executeCommand(const std::string& command, std::string& response);
};

#endif // COMMAND_PARSER_H
