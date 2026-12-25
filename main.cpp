
#include "tcp_server.h"

#define PORT 8080

int main() {
    TcpServer server;
    if (!server.start(PORT))
        return 1;

    while (true) {
        if (!server.acceptClient())
            break;
    }      

    return 0;
}
