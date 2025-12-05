#include "Server.h"

Server::Server(std::string port)
    : port(port),
      server_socket_fd(INVALID_SOCKET) {}

int Server::start() {
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        exit(1);
    }

    // Create server socket
    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == INVALID_SOCKET) {
        std::cerr << "Failed to create server socket. Error: "
                  << WSAGetLastError() << std::endl;
        WSACleanup();
        exit(1);
    }

    // Configure server socket
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(std::stoi(port));
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to port
    if (bind(server_socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        std::cerr << "Failed to bind server socket. Error: "
                  << WSAGetLastError() << std::endl;
        closesocket(server_socket_fd);
        WSACleanup();
        exit(1);
    }

    // Listen on socket
    if (listen(server_socket_fd, 5) == SOCKET_ERROR) {
        std::cerr << "Failed to listen on server socket. Error: "
                  << WSAGetLastError() << std::endl;
        closesocket(server_socket_fd);
        WSACleanup();
        exit(1);
    }

    std::cout << "Server started on port: " << port << std::endl;
    return server_socket_fd;
}

void Server::stop() {
    if (server_socket_fd != INVALID_SOCKET) {
        closesocket(server_socket_fd);
        WSACleanup();
    }
}

Server::~Server() {
    stop();
}
