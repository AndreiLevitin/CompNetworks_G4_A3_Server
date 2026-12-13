#pragma once

class TcpServer
{
private:
    int serverSocket;
    int port;

public:
    TcpServer(int port);
    ~TcpServer();

    bool start();
    int acceptClient();
};