#include <sys/time.h>
#include <sys/socket.h>

#include <iostream>

#include "RequestHandler.h"
#include "ClientConnection.h"
#include "TcpServer.h"

using namespace std;

int main() {

	TcpServer server(27000);

	if (!server.start()) {
		return 1;
	}

    cout << "Server started on port 27000" << endl;
	
	Discussion discussion(vector<Post>{});
	RequestHandler handler(discussion);

    while (true) {
        cout << "Waiting for client..." << endl;

        int clientSocket = server.acceptClient();
		if(clientSocket == -1)
		{
			break;
		}
        
		cout << "Client connected" << endl;

		ClientConnection connection(clientSocket);

		// Set a 15-second socket timeout
		timeval timeout;
		timeout.tv_sec = 15;
		timeout.tv_usec = 0;

		// Set receiving and sending timeouts
		if (setsockopt(clientSocket, SOL_SOCKET,
					SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1 ||
			setsockopt(clientSocket, SOL_SOCKET,
					SO_SNDTIMEO, &timeout, sizeof(timeout)) == -1)
		{
			cerr << "Error: Failed to configure timeout" << endl;
			continue;
		}

		string message;

		if (connection.receiveMessage(message))
			{
				cout << "Received complete message: "
					<< message << endl;

				string response = handler.handle(message);
				if (!connection.sendMessage(response))
				{
					cout << "Error: Failed to send response" << endl;
				}        
			}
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

        cout << "Client disconnected" << endl;
    }

    return 0;
}
