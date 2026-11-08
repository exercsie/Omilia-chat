#pragma once

#include <array>            // std::array

namespace Connection {
    inline int fd{ -1 }; // global file descriptor
    void startConnectionServer();
    void startConnectionClient();
    void sendMessage(char* msg, int size);
    std::array<char, 256> recvMessage();
    void remoteSettingsApplier();
    bool hasIncomingMessage();
}