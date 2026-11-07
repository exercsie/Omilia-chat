#pragma once

#include <arpa/inet.h>
#include <cstdint>

class Server {
    #pragma pack(push, 1)
    struct networkData {
        sockaddr_in serverAddress;  // 16 bytes
        int serverFileDescriptor;   // 4 bytes
        int clientFileDescriptor;   // 4 bytes
        int port;                   // 4 bytes
    };
    #pragma pack(pop)

    networkData serverNetworkData;
public:
    // constructor
    explicit Server(int p) noexcept : serverNetworkData{sockaddr_in{}, -1, -1, p} {
        initialiseServerConnection();
    }

    // destructor
    ~Server() noexcept;

    // wrapper
    void initialiseServerConnection() noexcept;

    // base server creators
    void createServerFileDescriptor() noexcept;
    void bindSocket() noexcept;
    void listenOnServerFileDescriptor() noexcept;
    void acceptConnection() noexcept;

    // getters
    [[nodiscard]] int getClientFileDescriptor() const noexcept{ return serverNetworkData.clientFileDescriptor; }
    [[nodiscard]] int getServerFileDescriptor() const noexcept{ return serverNetworkData.serverFileDescriptor; }
};