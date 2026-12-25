#pragma once

#include <string>
#include "system_controller.h"

class CommandParser {
private:
    SystemController systemController;

    enum class Command {
        PING,
        GET_HOST_INFO,
        UNKNOWN
    };

    Command parseCommand(const std::string& command) const;

public:
    CommandParser() = default;

    bool executeCommand(const std::string& command,
                        std::string& response) const;
};