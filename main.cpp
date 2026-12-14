#include <sys/time.h>
#include <sys/socket.h>

#include <iostream>
#include <csignal>

#include "RequestHandler.h"
#include "ClientConnection.h"
#include "TcpServer.h"
#include "PostStorage.h"



volatile sig_atomic_t serverRunning = 1;

void stopServer(int)
{
    serverRunning = 0;
}

using namespace std;

int main() {

	// Handle Ctrl+C
	struct sigaction action{};
	action.sa_handler = stopServer;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;

	sigaction(SIGINT, &action, nullptr);

	TcpServer server(27000);

	if (!server.start()) {
		return 1;
	}

    cout << "Server started on port 27000" << endl;
	
	PostStorage storage("posts.json");
	vector<Post> posts;

	// Load saved posts
	if (!storage.loadPosts(posts)) {
		cerr << "Failed to load posts" << endl;
		return 1;
	}

	Discussion discussion(posts);
	RequestHandler handler(discussion);

	cout << "Loaded " << posts.size() << " posts" << endl;

    while (serverRunning) {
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

				// Replace oversized response with a short error message
				if (response.size() > 1024 * 1024)
				{
					response = R"({"status":"ERROR","message":"Response exceeds 1 MB limit"})";
				}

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

	// Save posts before shutdown
	if (!storage.savePosts(discussion.getAllPosts())) {
		cerr << "Failed to save posts" << endl;
		return 1;
	}

	cout << "Posts saved successfully" << endl;

    return 0;
}
