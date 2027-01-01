#pragma once

#include "Gui.hpp"

#include <array>            // std::array
#include <string_view>      // std::string_view

namespace Connection {
    inline int fd{ -1 }; // global file descriptor
    void startConnectionServer();
    void startConnectionClient();
    bool sendMessage(char* msg, int size);
    [[nodiscard]] std::array<char, MainTextDataConstants::BUFFERSIZE> recvMessage();
    bool remoteSettingsApplier(std::string_view msg);
    bool hasIncomingMessage();
    void closeConnection();
    void destructPointers();
}