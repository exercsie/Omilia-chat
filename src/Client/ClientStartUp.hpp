#pragma once

#include <arpa/inet.h>
#include <string>

class Client {
    #pragma pack(push, 1)
    struct networkData {
        std::string ip;             // 32 bytes
        sockaddr_in serverAddress;  // 16 bytes
        int sock;                   // 4 bytes
        int port;                   // 4 bytes
    };
    #pragma pack(pop)

    networkData clientNetworkData;
public:
    // constructor
    explicit Client(const std::string& ip, int p) noexcept : clientNetworkData{ip, {}, -1, p} {
        initialiseClientConnection();
    }

    // destructor
    ~Client() noexcept;

    // wrapper
    void initialiseClientConnection() noexcept;

    // core client connectors
    void createClientSocket() noexcept;
    void connectToServer() noexcept;

    // getter
    [[nodiscard]] int getClientSocket() const noexcept{ return clientNetworkData.sock; }
};