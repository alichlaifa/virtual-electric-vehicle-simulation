#include "system_controller.h"

#include <sys/utsname.h>
#include <sys/sysinfo.h>

#include <sstream>
#include <cerrno>
#include <cstring>

std::string SystemController::getSystemInfo() const {

    struct utsname systemInfo{};
    struct sysinfo memoryInfo{};

    if (uname(&systemInfo) < 0) {
        return std::string("ERROR: ") + strerror(errno);
    }

    if (sysinfo(&memoryInfo) < 0) {
        return std::string("ERROR: ") + strerror(errno);
    }

    unsigned long long totalRAM =
        static_cast<unsigned long long>(memoryInfo.totalram)
        * memoryInfo.mem_unit;

    unsigned long long freeRAM =
        static_cast<unsigned long long>(memoryInfo.freeram)
        * memoryInfo.mem_unit;

    std::ostringstream response;

    response << "Kernel: " << systemInfo.sysname << '\n';
    response << "Release: " << systemInfo.release << '\n';
    response << "Architecture: " << systemInfo.machine << '\n';
    response << "Total RAM: " << totalRAM / (1024 * 1024) << " MiB\n";
    response << "Free RAM: " << freeRAM / (1024 * 1024) << " MiB\n";
    response << "Uptime: " << memoryInfo.uptime << " seconds\n";

    return response.str();
}