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
#include "ClientConnection.h"

using namespace std;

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

ClientConnection connection(ConnectionSocket);

string message;

if (connection.receiveMessage(message))
        {
            cout << "Received complete message: "
                 << message << endl;

string response = handler.handle(message);
if (!connection.sendMessage(response))
{
    cout << "Error: Failed to send response" << endl;
}        }
        else
        {
            cout << "Error: Invalid or incomplete message"
                 << endl;

            string response =
                R"({"status":"ERROR","message":"Invalid request"})";

if (!connection.sendMessage(response))
{
    cout << "Error: Failed to send response" << endl;
}
        }
  

        close(ConnectionSocket);

        cout << "Client disconnected" << endl;
    }

    return 0;
}
