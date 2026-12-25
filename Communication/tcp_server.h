#pragma once

#include <string>
#include "command_parser.h"

class TcpServer {
private:
    int serverSocket;
    int clientSocket;

    CommandParser commandParser;

    static constexpr int BUFFER_SIZE = 1024;

public:
    TcpServer();
    ~TcpServer();

    TcpServer(const TcpServer&) = delete;
    TcpServer& operator=(const TcpServer&) = delete;

    bool start(int port);
    bool acceptClient();

    bool sendMessage(const char* message);
    bool receiveMessage(std::string& message);

    void stop();
};