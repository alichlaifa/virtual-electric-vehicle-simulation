#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
#include "command_parser.h"

#define BUFFER_SIZE 1024

class TcpServer {
    private:
        int serverSocket;
        int clientSocket;
        CommandParser commandParser;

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