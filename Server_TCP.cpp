#include <sys/time.h>
#include <string>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string>
#include <algorithm>
#include <cerrno>
#include "RequestHandler.h"

using namespace std;

const size_t MAX_MESSAGE_SIZE = 1024 * 1024;

bool receiveMessage(int ConnectionSocket, string& message)
{
    string lengthPrefix;
    char character;

    // Receive the length prefix
    while (true)
    {
        ssize_t bytes = recv(ConnectionSocket,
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

        ssize_t bytes = recv(ConnectionSocket,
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


bool sendMessage(int ConnectionSocket, const string& message)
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
            ConnectionSocket,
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


int main() {
	int ServerSocket;
	ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if(ServerSocket == -1) {
		cout << "Error: Failed to create ServerSocket" << endl;
		return 1;
	}
	sockaddr_in SvrAddr;
	memset(&SvrAddr, 0, sizeof(SvrAddr));
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_addr.s_addr = INADDR_ANY;
	SvrAddr.sin_port = htons(27000);
	if(bind(ServerSocket, (struct sockaddr *)&SvrAddr, sizeof(SvrAddr)) == -1) {
		close(ServerSocket);
		cout << "Error: Failed to bind ServerSocket" << endl;
		return 1;
	}
	if(listen(ServerSocket, 1) == -1) {
		close(ServerSocket);
		cout << "Error: listen failed to configure ServerSocket" << endl;
		return 1;
	}
	


    cout << "Server started on port 27000" << endl;
Discussion discussion(vector<Post>{});
RequestHandler handler(discussion);

    while (true) {
        cout << "Waiting for client..." << endl;

        int ConnectionSocket;
        ConnectionSocket = accept(ServerSocket, NULL, NULL);

        if (ConnectionSocket == -1) {
            cout << "Error: accept failed" << endl;
            break;
        }

        cout << "Client connected" << endl;


// Set a 15-second socket timeout
timeval timeout;
timeout.tv_sec = 15;
timeout.tv_usec = 0;

// Set receiving and sending timeouts
if (setsockopt(ConnectionSocket, SOL_SOCKET,
               SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1 ||
    setsockopt(ConnectionSocket, SOL_SOCKET,
               SO_SNDTIMEO, &timeout, sizeof(timeout)) == -1)
{
    cerr << "Error: Failed to configure timeout" << endl;
    close(ConnectionSocket);
    continue;
}

        string message;

        if (receiveMessage(ConnectionSocket, message))
        {
            cout << "Received complete message: "
                 << message << endl;

string response = handler.handle(message);
if (!sendMessage(ConnectionSocket, response))
{
    cout << "Error: Failed to send response" << endl;
}        }
        else
        {
            cout << "Error: Invalid or incomplete message"
                 << endl;

            string response =
                R"({"status":"ERROR","message":"Invalid request"})";

if (!sendMessage(ConnectionSocket, response))
{
    cout << "Error: Failed to send response" << endl;
}
        }
  

        close(ConnectionSocket);

        cout << "Client disconnected" << endl;
    }

    close(ServerSocket);
    return 0;
}
