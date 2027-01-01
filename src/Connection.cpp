#include "Client/ClientStartUp.hpp"
#include "Connection.hpp"
#include "Gui.hpp"
#include "Server/ServerStartUp.hpp"

#include <array>            // std::array
#include <cstdint>          // std::int64_t
#include <format>           // std::format
#include <memory>           // std::unique_ptr, std::make_unique
#include <optional>         // std::optional
#include <poll.h>           // poll
#include <string>           // std::string
#include <string_view>      // std::string_view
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
    if(bytesSent > 0) {
        return true;
    }

    return false;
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
    if(msg == settings_buffer_flags._flag_hide_chat_room_name_1) {
        settings_flags._hide_chat_room_name = true;
        return true;
    }

    if(msg == settings_buffer_flags._flag_hide_chat_room_name_0) {
        settings_flags._hide_chat_room_name = false;
        return true;
    }

    if(msg == settings_buffer_flags._clear_chat) {
        settings_flags._clear_chat = true;
        return true;
    }

    if(msg.starts_with(settings_buffer_flags._change_username)) {
        const std::string oldOtherUsernameForComparison{ user_data.otherUserName };
        user_data.otherUserName = msg.substr(sizeof(settings_buffer_flags._change_username));
        if(user_data.otherUserName != oldOtherUsernameForComparison) {
            optionalLogHandling(std::optional<std::string>(std::format("[SUCCESS]: User {} changed their username to {}", oldOtherUsernameForComparison,
                 user_data.otherUserName)));
        }

        return true;
    }

    if(msg == settings_buffer_flags._find_new_session_flag) {
        settings_flags._find_new_session = true;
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