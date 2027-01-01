#include "Client/ClientStartUp.hpp"
#include "Connection.hpp"
#include "Gui.hpp"
#include "Server/ServerStartUp.hpp"

#include <array>            // std::array
#include <cstdint>          // std::int64_t
#include <memory>           // std::unique_ptr, std::make_unique
#include <poll.h>           // poll
#include <string>           // std::string
#include <sys/socket.h>     // send, recv

namespace ptrs {
    std::unique_ptr<Server> server;
    std::unique_ptr<Client> client;
}

void Connection::startConnectionServer() {
    if(!chat_room_flags._toggle_start_connection_server) {
        return;
    }
    
    destructPointers();
    ptrs::server = std::make_unique<Server>(text_box_data.port);
    chat_room_flags._toggle_start_connection_server = false;
    chat_room_flags._send_chat_room_name = true;
}
    
void Connection::startConnectionClient() {
    if(!chat_room_flags._toggle_start_connection_client) {
        return;
    }

    destructPointers();
    ptrs::client = std::make_unique<Client>(text_box_data.ip, text_box_data.port);
    chat_room_flags._toggle_start_connection_client = false;
    chat_room_flags._receive_chat_room_name = true;
}

bool Connection::sendMessage(char* msg, int size) {
    std::int64_t bytesSent = send(fd, msg, size, 0);
    return bytesSent > 0;
}

std::array<char, MainTextDataConstants::BUFFERSIZE> Connection::recvMessage() {
    std::array<char, MainTextDataConstants::BUFFERSIZE> buffer{};

    const int bytesRecevied = recv(fd, buffer.data(), buffer.size(), 0);
    return (bytesRecevied > 0) ? buffer : std::array<char, MainTextDataConstants::BUFFERSIZE>{};
}

bool Connection::hasIncomingMessage() {
    pollfd pfd{};
    pfd.fd = fd;
    pfd.events = POLLIN;

    int result = poll(&pfd, 1, 0);
    
    return result > 0;
}

void Connection::closeConnection() {
    destructPointers();
    text_box_data.chatRoomName.clear();
    user_data.otherUserName.clear();
    text_box_data.port = 0;
    if(!text_box_data.messagesVec.empty()) {
        settings_flags._clear_chat = true;
    } else if(!text_box_data.inputMessage.empty()) {
        text_box_data.inputMessage.clear();
    }

    chat_room_flags._is_client = false; // reset both client and server status to false
    chat_room_flags._is_server = false;
}

void Connection::destructPointers() {
    ptrs::client.reset();
    ptrs::server.reset();
    fd = -1;
}