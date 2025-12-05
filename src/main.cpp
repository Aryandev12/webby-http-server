#include<thread>
#include "Server.h"
#include <string.h>
#include"request.h"
#include"response.h"
#include<WinSock2.h>
#include<ws2tcpip.h>
using namespace std;


//utility function to log the serving of a file.
void logServingFile(const std::string& path, const std::string& mimetype) {
    std::cout << "Serving file: " << path << " with MIME type: " << mimetype << std::endl;
}

void handleClient(SOCKET client_socket_fd){
    char client_req_buffer[4096];
    int bytes_received = recv(client_socket_fd, client_req_buffer, 4096, 0);

    if (bytes_received <= 0) {
        closesocket(client_socket_fd);
        return;
    }

    client_req_buffer[bytes_received] = '\0';

    HttpRequest req;
    req.parseRequest(client_req_buffer);

    std::string mimetype = req.getMimeType(req.path);

    HttpResponse res;

    std::string body;
    if (mimetype == "image/jpeg" || mimetype == "image.png" ||
        mimetype == "image/x-icon") 
    {
        body = req.readBinaryFile(req.path);
    } 
    else 
    {
        body = req.readHtmlFile(req.path);
    }

    std::string response = res.frameHttpResponse("200", "OK", req.headers, body, mimetype);

    send(client_socket_fd, response.c_str(), response.size(), 0);
    closesocket(client_socket_fd);
}


int main(int argc, char* argv[]){
    Server server = Server(argv[1]);
    struct sockaddr_in client_addr;
    int client_addr_size;
    SOCKET s_fd;
    s_fd = server.start();
    client_addr_size = sizeof(struct sockaddr_in);

    while(1){
        SOCKET client_socket_fd = accept(s_fd, (struct sockaddr*)&client_addr, &client_addr_size);
        if (client_socket_fd == INVALID_SOCKET) {
            std::cerr << "Failed to accept client request." << std::endl;
            exit(1);
        }
        std::thread clientThread(handleClient, client_socket_fd);
        clientThread.detach();
    }
    return 0;
}