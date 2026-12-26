#include "Gui.hpp"
#include "Client/ClientStartUp.hpp"
#include "Connection.hpp"
#include "Server/ServerStartUp.hpp"

#include <array>            // std::array
#include <string_view>      // std::string_view
#include <poll.h>           // poll

void Connection::startConnectionServer() {
    if(!chat_room_flags._toggle_start_connection_server) {
        return;
    }
    
    static Server server(text_box_data.port);
    chat_room_flags._toggle_start_connection_server = false;
    chat_room_flags._send_chat_room_name = true;
}
    
void Connection::startConnectionClient() {
    if(!chat_room_flags._toggle_start_connection_client) {
        return;
    }

    static Client client(text_box_data.ip, text_box_data.port);
    chat_room_flags._toggle_start_connection_client = false;
    chat_room_flags._receive_chat_room_name = true;
}

void Connection::sendMessage(char* msg, int size) {
    send(fd, msg, size, 0);
}

std::array<char, MainTextDataConstants::BUFFERSIZE> Connection::recvMessage() {
    std::array<char, MainTextDataConstants::BUFFERSIZE> buffer{};

    const int bytesRecevied = recv(fd, buffer.data(), buffer.size(), 0);
    if(bytesRecevied <= 0) {
        return{};
    }

    return buffer;
}

bool Connection::remoteSettingsApplier(std::string_view msg) {
    if(msg == "/flag:chatRoomNameHide1") {
        settings_flags._hide_chat_room_name = true;
        return true;
    }

    if(msg == "/flag:chatRoomNameHide0") {
        settings_flags._hide_chat_room_name = false;
        return true;
    }

    if(msg == "/flag:clearChat") {
        settings_flags._clear_chat = true;
        return true;
    }

    return false;
}

bool Connection::hasIncomingMessage() {
    pollfd pfd{};
    pfd.fd = fd;
    pfd.events = POLLIN;

    int result = poll(&pfd, 1, 0);
    
    return result > 0;
}