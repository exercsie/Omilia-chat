#include "../Connection.hpp"
#include "ClientStartUp.hpp"

#include <arpa/inet.h>      // inet_pton
#include <cstdlib>          // std::exit
#include <cstring>          // memset
#include <iostream>         // std::cerr
#include <netinet/in.h>     // sockaddr_in, htons
#include <print>            // std::print
#include <sys/socket.h>     // AF_INET, connet, socket
#include <unistd.h>         // close

Client::~Client() noexcept {
    if(clientNetworkData.sock != -1) {
        close(clientNetworkData.sock);
    }
}

void Client::initialiseClientConnection() noexcept {
    createClientSocket();
    connectToServer();
}

void Client::createClientSocket() noexcept {
    clientNetworkData.sock = socket(AF_INET, SOCK_STREAM, 0);
    if(clientNetworkData.sock == -1) {
        std::println(std::cerr, "Socket creation failed");
        std::exit(1);
    }

    std::println("Socket created!");
    std::println("Client's socket {}", getClientSocket());
}

void Client::connectToServer() noexcept {
    std::memset(&clientNetworkData.serverAddress, 0, sizeof(clientNetworkData.serverAddress));
    clientNetworkData.serverAddress.sin_family = AF_INET;
    clientNetworkData.serverAddress.sin_port = htons(clientNetworkData.port);

    int ipInt = inet_pton(AF_INET, clientNetworkData.ip.c_str(), &clientNetworkData.serverAddress.sin_addr);
    if(ipInt < 1) {
        std::println(std::cerr, "Invalid IP");
        std::exit(1);
    }

    int connectionEstablished = connect(clientNetworkData.sock, reinterpret_cast<sockaddr*>(&clientNetworkData.serverAddress), sizeof(clientNetworkData.serverAddress));
    if(connectionEstablished == -1) {
        std::println(std::cerr, "Connection failed!");
        close(clientNetworkData.sock);
        std::exit(1);
    } 

    Connection::fd = clientNetworkData.sock;

    std::println("Connection established on IP: {} and on PORT: {}", clientNetworkData.ip, clientNetworkData.port);
}