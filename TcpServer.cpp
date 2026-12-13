#include "TcpServer.h"
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstdio>
#include <cerrno>

// Constructor
TcpServer::TcpServer(int port)
{
    this->port = port;
    serverSocket = -1;
}

// Destructor
TcpServer::~TcpServer()
{
    if (serverSocket != -1) {
        close(serverSocket);
    }
}

bool TcpServer::start()
{
    // Create TCP socket
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (serverSocket == -1) {
        perror("Socket creation failed");
        return false;
    }

    // Allow reusing the port after server restart
    int option = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               &option, sizeof(option));

    // Configure server address
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(port);

    // Bind socket to the address and port
    if (bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("Bind failed");
        close(serverSocket);
        serverSocket = -1;
        return false;
    }

    // Start listening for connections
    if (listen(serverSocket, 5) == -1) {
        perror("Listen failed");
        close(serverSocket);
        serverSocket = -1;
        return false;
    }

    return true;
}

int TcpServer::acceptClient()
{
    // Wait for a client connection
    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == -1 && errno != EINTR) {
        perror("Accept failed");
    }

    return clientSocket;
}