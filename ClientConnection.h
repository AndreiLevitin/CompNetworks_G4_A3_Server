#pragma once

#include <string>

using namespace std;

class ClientConnection 
{
private:
    int socketFd;
public:
    ClientConnection(int socketFd);
    ~ClientConnection();
    
    bool receiveMessage(string& message);
    bool sendMessage(const string& message);
};