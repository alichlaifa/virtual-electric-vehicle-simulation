#pragma once

#include <cstddef>
#include <string>

#include "command_parser.h"
#include "vehicle_simulator.h"

class TcpServer {
private:
    int serverSocket;
    int clientSocket;

    CommandParser commandParser;

    static constexpr std::size_t BUFFER_SIZE = 1024;
    static constexpr std::size_t MAX_COMMAND_SIZE = 1024;

public:
    explicit TcpServer(VehicleSimulator& simulator);
    ~TcpServer();

    TcpServer(const TcpServer&) = delete;
    TcpServer& operator=(const TcpServer&) = delete;

    bool start(int port);
    bool acceptClient();

    bool sendMessage(const std::string& message);

    void stop();
};