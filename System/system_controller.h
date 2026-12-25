#pragma once

#include <string>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sstream>
#include <cerrno>
#include <cstring>

class SystemController {
public:
    SystemController() = default;

    std::string getSystemInfo() const;
};
