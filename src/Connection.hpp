#pragma once

#include <array>            // std::array
#include <string_view>      // std::string_view

namespace Connection {
    inline int fd{ -1 }; // global file descriptor
    void startConnectionServer();
    void startConnectionClient();
    void sendMessage(char* msg, int size);
    std::array<char, 256> recvMessage();
    bool remoteSettingsApplier(std::string_view msg);
    bool hasIncomingMessage();
}