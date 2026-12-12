#include <string>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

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

    while (true) {
        cout << "Waiting for client..." << endl;

        int ConnectionSocket;
        ConnectionSocket = accept(ServerSocket, NULL, NULL);

        if (ConnectionSocket == -1) {
            cout << "Error: accept failed" << endl;
            break;
        }

        cout << "Client connected" << endl;

        char RxBuffer[256] = {};

        ssize_t bytes = recv(ConnectionSocket, RxBuffer,
                             sizeof(RxBuffer) - 1, 0);

        if (bytes < 0) {
            cout << "Error: recv failed" << endl;
        }
        else if (bytes == 0) {
            cout << "Client closed connection" << endl;
        }
        else {
            RxBuffer[bytes] = '\0';

            cout << "Received: " << RxBuffer << endl;

            string response =
                R"({"status":"OK","message":"Post received"})";

            send(ConnectionSocket, response.c_str(),
                 response.size(), MSG_NOSIGNAL);
        }

        close(ConnectionSocket);

        cout << "Client disconnected" << endl;
    }

    close(ServerSocket);
    return 0;
}
