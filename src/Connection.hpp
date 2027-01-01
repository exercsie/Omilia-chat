#pragma once

#include "Gui.hpp"

#include <array>            // std::array

namespace Connection {
    inline int fd{ -1 }; // global file descriptor
    void startConnectionServer();
    void startConnectionClient();
    bool sendMessage(char* msg, int size);
    [[nodiscard]] std::array<char, MainTextDataConstants::BUFFERSIZE> recvMessage();
    bool hasIncomingMessage();
    void closeConnection();
    void destructPointers();
}