#include "ClientConnection.h"

#include <unistd.h>
#include <sys/socket.h>
#include <algorithm>
#include <cerrno>
#include <string>

const size_t MAX_MESSAGE_SIZE = 1024 * 1024;

ClientConnection::ClientConnection(int socketFd) 
    : socketFd(socketFd) {}

ClientConnection::~ClientConnection()
{
    if(socketFd >= 0) {
        close(socketFd);
    }
}

bool ClientConnection::receiveMessage(string& message) 
{
    string lengthPrefix;
    char character;

    // Receive the length prefix
    while (true)
    {
        ssize_t bytes = recv(socketFd,
                             &character, 1, 0);

        if (bytes < 0 && errno == EINTR)
            continue;

        if (bytes <= 0)
            return false;

        // Colon marks the end of the length prefix
        if (character == ':')
            break;

        // Only allow numbers in the length prefix
        if (character < '0' || character > '9')
            return false;

        lengthPrefix += character;

        // Prevent excessively long length prefixes
        if (lengthPrefix.size() > 7)
            return false;
    }

    if (lengthPrefix.empty())
        return false;

    // Convert the length from string to number
    size_t messageLength = stoul(lengthPrefix);

    // Validate the message size
    if (messageLength == 0 ||
        messageLength > MAX_MESSAGE_SIZE)
        return false;

    message.clear();

    char RxBuffer[4096];

    // Continue receiving until the message is complete
    while (message.size() < messageLength)
    {
        size_t remaining = messageLength - message.size();

        ssize_t bytes = recv(socketFd,
                             RxBuffer,
                             min(sizeof(RxBuffer), remaining),
                             0);

        if (bytes < 0 && errno == EINTR)
            continue;

        if (bytes <= 0)
            return false;

        message.append(RxBuffer, bytes);
    }

    return true;
}

bool ClientConnection::sendMessage(const string& message)
{
    // Validate message size
    if (message.empty() || message.size() > MAX_MESSAGE_SIZE)
        return false;

    // Add the length prefix
    string framedMessage =
        to_string(message.size()) + ":" + message;

    size_t totalSent = 0;

    // Continue sending until the entire message is sent
    while (totalSent < framedMessage.size())
    {
        ssize_t bytes = send(
            socketFd,
            framedMessage.c_str() + totalSent,
            framedMessage.size() - totalSent,
            MSG_NOSIGNAL
        );

        if (bytes < 0 && errno == EINTR)
            continue;

        if (bytes <= 0)
            return false;

        totalSent += bytes;
    }

    return true;
}