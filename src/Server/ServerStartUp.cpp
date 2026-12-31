#include "../Connection.hpp"
#include "ServerStartUp.hpp"

#include <arpa/inet.h>       // htons
#include <cstdlib>           // std::exit
#include <cstring>           // memset
#include <iostream>          // std::cerr
#include <netinet/in.h>      // sockaddr_in, INADDR_ANY
#include <print>             // std::println
#include <sys/socket.h>      // bind, accept, listen
#include <unistd.h>          // close

Server::~Server() noexcept {
    if(serverNetworkData.serverFileDescriptor != -1) {
        close(serverNetworkData.serverFileDescriptor);
    }
    
    if(serverNetworkData.clientFileDescriptor != -1) {
        close(serverNetworkData.clientFileDescriptor);
    }
}

void Server::initialiseServerConnection() noexcept {
    createServerFileDescriptor();
    bindSocket();
    listenOnServerFileDescriptor();
    acceptConnection();
}

void Server::createServerFileDescriptor() noexcept {
    serverNetworkData.serverFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if(serverNetworkData.serverFileDescriptor == -1) {
        std::println(std::cerr, "Socket creation failed");
        std::exit(1);
    }

    std::println("Socket created!");
}

void Server::bindSocket() noexcept {
    std::memset(&serverNetworkData.serverAddress, 0, sizeof(serverNetworkData.serverAddress));
    serverNetworkData.serverAddress.sin_family = AF_INET;
    serverNetworkData.serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverNetworkData.serverAddress.sin_port = htons(serverNetworkData.port);

    int bindSock = bind(serverNetworkData.serverFileDescriptor, reinterpret_cast<sockaddr*>(&serverNetworkData.serverAddress), sizeof(serverNetworkData.serverAddress));
    if(bindSock == -1) {
        std::println(std::cerr, "Bind failed");
        std::exit(1);
    }

    std::println("Socket binded!");
}

void Server::listenOnServerFileDescriptor() noexcept {
    int listening = listen(serverNetworkData.serverFileDescriptor, 1);
    if(listening == -1) {
        std::println(std::cerr, "Listening failed");
        std::exit(1);
    }

    std::println("Listening on PORT: {}", serverNetworkData.port);
    std::println("Server file descriptor {}", getServerFileDescriptor());
    std::println("Client's server file descriptor {}", getClientFileDescriptor());
}

void Server::acceptConnection() noexcept {
    sockaddr_in clientAddress{};
    socklen_t clientLength = sizeof(clientAddress);
    serverNetworkData.clientFileDescriptor = accept(serverNetworkData.serverFileDescriptor, reinterpret_cast<sockaddr*>(&clientAddress), &clientLength);
    if(serverNetworkData.clientFileDescriptor == -1) {
        std::println(std::cerr, "Connection failed!");
        return;
    }

    Connection::fd = serverNetworkData.clientFileDescriptor;

    std::println("Connection established on PORT: {}", serverNetworkData.port);
}