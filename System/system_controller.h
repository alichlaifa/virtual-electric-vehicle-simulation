#pragma once

#include <string>

class SystemController {
public:
    SystemController() = default;

    std::string getSystemInfo() const;
};