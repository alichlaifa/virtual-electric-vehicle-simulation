
#include "tcp_server.h"

#include <iostream>
#include <cstring>
#include <cerrno>
#include <string>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

TcpServer::TcpServer()
    : serverSocket(-1), clientSocket(-1) {}

TcpServer::~TcpServer() {
    stop();
}

bool TcpServer::start(int port) {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        std::cerr << "Socket creation failed: "
                  << strerror(errno) << '\n';
        return false;
    }

    int opt = 1;

    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
                   &opt, sizeof(opt)) < 0) {
        std::cerr << "Setsockopt failed: "
                  << strerror(errno) << '\n';
        stop();
        return false;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket,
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

bool TcpServer::acceptClient() {
    std::cout << "Waiting for a client...\n";

    // Accept a client, retrying if interrupted.
    while (true) {
        clientSocket = accept(serverSocket, nullptr, nullptr);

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
                static_cast<size_t>(bytesReceived)
            );

            // Extract complete newline-delimited messages.
            size_t newlinePosition;

            while ((newlinePosition = pendingData.find('\n'))
                   != std::string::npos) {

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

                commandParser.executeCommand(
                    receivedMessage,
                    response
                );

                response += '\n';

                if (!sendMessage(response.c_str())) {
                    std::cerr << "Failed to send response\n";
                    goto cleanup;
                }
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
        break;
    }

cleanup:

    if (clientSocket >= 0) {
        close(clientSocket);
        clientSocket = -1;
    }

    std::cout << "Client connection closed.\n";

    return true;
}

bool TcpServer::sendMessage(const char* message) {
    if (clientSocket < 0 || message == nullptr) {
        return false;
    }

    size_t totalSent = 0;
    size_t messageLength = std::strlen(message);

    while (totalSent < messageLength) {
        ssize_t bytesSent = send(
            clientSocket,
            message + totalSent,
            messageLength - totalSent,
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

        totalSent += static_cast<size_t>(bytesSent);
    }

    return true;
}

bool TcpServer::receiveMessage(std::string& message) {
    if (clientSocket < 0) {
        return false;
    }

    char buffer[BUFFER_SIZE];

    while (true) {
        ssize_t bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0
        );

        if (bytesReceived > 0) {
            message.assign(
                buffer,
                static_cast<size_t>(bytesReceived)
            );
            return true;
        }

        if (bytesReceived == 0) {
            std::cout << "Client disconnected.\n";
            return false;
        }

        if (errno == EINTR) {
            continue;
        }

        std::cerr << "Receive failed: "
                  << strerror(errno) << '\n';
        return false;
    }
}

void TcpServer::stop() {
    if (clientSocket >= 0) {
        close(clientSocket);
        clientSocket = -1;
    }

    if (serverSocket >= 0) {
        close(serverSocket);
        serverSocket = -1;
    }
}
