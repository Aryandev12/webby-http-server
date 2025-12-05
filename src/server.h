#ifndef SERVER_H
#define SERVER_H
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")


class Server{
    public:
        std::string port;
        SOCKET server_socket_fd;

        Server(std::string port);

        int start();
        void stop();
        ~Server();
};

#endif