#include "../ClientConnection.h"

#include <iostream>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

using namespace std;

// Test: Create client connection - Happy path for the client connection
bool testCreateConnection() 
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (clientSocket == -1) {
        cout << "testCreateConnection: FAIL - "
             << strerror(errno) << endl;
        return false;
    }

    ClientConnection connection(clientSocket);

    cout << "testCreateConnection: PASS" << endl;
    return true;
}

// Test: Socket closes when ClientConnection is destroyed
bool testCloseConnection()
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (clientSocket == -1) {
        cout << "testCloseConnection: FAIL - Cannot create socket" << endl;
        return false;
    }

    {
        ClientConnection connection(clientSocket);
    } // Destructor is called here

    if (fcntl(clientSocket, F_GETFD) != -1 || errno != EBADF) {
        cout << "testCloseConnection: FAIL - Socket is not closed" << endl;
        return false;
    }

    cout << "testCloseConnection: PASS" << endl;
    return true;
}

int main () {
    bool allPassed = true;

    if (!testCreateConnection()) allPassed = false;
    if (!testCloseConnection()) allPassed = false;

    // Add more tests here

    return allPassed ? 0 : 1;
}

