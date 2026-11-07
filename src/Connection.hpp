#pragma once

#include "Gui.hpp"

#include "Server/ServerStartUp.hpp"
#include "Client/ClientStartUp.hpp"
#include <array>
#include <print>

namespace Connection {
    inline int fd{ -1 };

    static void startConnectionServer() {
        if(!chat_room_flags._toggle_start_connection_server) {
            return;
        }
    
        static Server server(text_box_data.port);
        chat_room_flags._toggle_start_connection_server = false;
    }
    
    static void startConnectionClient() {
        if(!chat_room_flags._toggle_start_connection_client) {
            return;
        }
    
        static Client client(text_box_data.ip, text_box_data.port);
        chat_room_flags._toggle_start_connection_client = false;
    }

    static void sendMessage(char* msg, int size) {
        send(fd, msg, size, 0);
        std::println("Send {}", msg);
    }

    static std::array<char, 256> recvMessage() {
        std::array<char, 256> buffer{};

        const int bytesRecevied = recv(fd, buffer.data(), buffer.size(), 0);
        if(bytesRecevied <= 0) {
            return{};
        }

        return buffer;
    }
}