#include "tcp_server.h"

#include <iostream>
#include <cstring>
#include <cerrno>
#include <string>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

TcpServer::TcpServer(VehicleSimulator& simulator)
    : serverSocket(-1),
      clientSocket(-1),
      commandParser(simulator)
{
}

TcpServer::~TcpServer()
{
    stop();
}

bool TcpServer::start(int port)
{
    // Validate the port number.
    if (port < 1 || port > 65535) {
        std::cerr << "Invalid port number.\n";
        return false;
    }

    // Prevent starting an already initialized server.
    if (serverSocket >= 0) {
        std::cerr << "Server is already initialized.\n";
        return false;
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        std::cerr << "Socket creation failed: "
                  << strerror(errno) << '\n';
        return false;
    }

    int opt = 1;

    if (setsockopt(
            serverSocket,
            SOL_SOCKET,
            SO_REUSEADDR,
            &opt,
            sizeof(opt)) < 0) {

        std::cerr << "Setsockopt failed: "
                  << strerror(errno) << '\n';

        stop();
        return false;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(static_cast<uint16_t>(port));
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(
            serverSocket,
            reinterpret_cast<sockaddr*>(&serverAddress),
            sizeof(serverAddress)) < 0) {

        std::cerr << "Bind failed: "
                  << strerror(errno) << '\n';

        stop();
        return false;
    }

    if (listen(serverSocket, 5) < 0) {
        std::cerr << "Listen failed: "
                  << strerror(errno) << '\n';

        stop();
        return false;
    }

    std::cout << "Server listening on port "
              << port << "...\n";

    return true;
}

bool TcpServer::acceptClient()
{
    if (serverSocket < 0) {
        std::cerr << "Server is not initialized.\n";
        return false;
    }

    std::cout << "Waiting for a client...\n";

    // Accept a client, retrying if interrupted.
    while (true) {

        clientSocket = accept(
            serverSocket,
            nullptr,
            nullptr
        );

        if (clientSocket >= 0) {
            break;
        }

        if (errno == EINTR) {
            continue;
        }

        std::cerr << "Accept failed: "
                  << strerror(errno) << '\n';

        return false;
    }

    std::cout << "Client connected!\n";

    std::string pendingData;
    char buffer[BUFFER_SIZE];

    // Assume the session is successful until an error occurs.
    bool sessionSuccessful = true;

    while (true) {

        ssize_t bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0
        );

        if (bytesReceived > 0) {

            pendingData.append(
                buffer,
                static_cast<std::size_t>(bytesReceived)
            );

            std::size_t newlinePosition;

            // Extract complete newline-delimited messages.
            while ((newlinePosition = pendingData.find('\n'))
                   != std::string::npos) {

                // Reject commands that exceed the allowed size.
                if (newlinePosition > MAX_COMMAND_SIZE) {
                    std::cerr << "Command too large.\n";
                    sessionSuccessful = false;
                    break;
                }

                std::string receivedMessage =
                    pendingData.substr(0, newlinePosition);

                pendingData.erase(0, newlinePosition + 1);

                // Remove optional carriage return.
                if (!receivedMessage.empty() &&
                    receivedMessage.back() == '\r') {

                    receivedMessage.pop_back();
                }

                std::cout << "Received: ["
                          << receivedMessage << "]\n";

                std::string response;

                const bool commandRecognized =
                    commandParser.executeCommand(
                        receivedMessage,
                        response
                    );

                if (!commandRecognized) {
                    std::cout << "Unknown command received.\n";
                }

                response += '\n';

                if (!sendMessage(response)) {
                    std::cerr << "Failed to send response.\n";
                    sessionSuccessful = false;
                    break;
                }
            }

            if (!sessionSuccessful) {
                break;
            }

            // An incomplete command must also respect the limit.
            if (pendingData.size() > MAX_COMMAND_SIZE) {
                std::cerr << "Incomplete command too large.\n";
                sessionSuccessful = false;
                break;
            }

            continue;
        }

        if (bytesReceived == 0) {
            std::cout << "Client disconnected.\n";
            break;
        }

        if (errno == EINTR) {
            continue;
        }

        std::cerr << "Receive failed: "
                  << strerror(errno) << '\n';

        sessionSuccessful = false;
        break;
    }

    // Close the connected client socket.
    if (clientSocket >= 0) {
        close(clientSocket);
        clientSocket = -1;
    }

    std::cout << "Client connection closed.\n";

    return true;
}

bool TcpServer::sendMessage(const std::string& message)
{
    if (clientSocket < 0) {
        return false;
    }

    std::size_t totalSent = 0;

    while (totalSent < message.size()) {

        ssize_t bytesSent = send(
            clientSocket,
            message.data() + totalSent,
            message.size() - totalSent,
            MSG_NOSIGNAL
        );

        if (bytesSent < 0) {

            if (errno == EINTR) {
                continue;
            }

            std::cerr << "Send failed: "
                      << strerror(errno) << '\n';

            return false;
        }

        if (bytesSent == 0) {
            return false;
        }

        totalSent += static_cast<std::size_t>(bytesSent);
    }

    return true;
}

void TcpServer::stop()
{
    if (clientSocket >= 0) {
        close(clientSocket);
        clientSocket = -1;
    }

    if (serverSocket >= 0) {
        close(serverSocket);
        serverSocket = -1;
    }
}
