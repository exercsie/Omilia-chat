#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "TextBox.hpp"
#include "../Dependencies/imgui/misc/cpp/imgui_stdlib.h"

#include <array>            // std::array
#include <format>           // std::format
#include <print>            // std::println
#include <string>           // std::string

void TextBox::TextBoxMainView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_main_view_width_(), MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Text Box", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoTitleBar);

    sendUsername();
    receiveUsername();
    Options::showChatRoomName();
    if(settings_flags._show_num_of_users_connected) { // If num of users shown is disabled, do not call SameLine()
        ImGui::SameLine();
    }

    Options::showNumOfUsersConnected();

    if(settings_flags._show_currently_connected_to_user) {
        ImGui::SameLine();
    }
    
    Options::showConnectedToUsername();
    sendChatRoomName();
    receiveChatRoomName();
    textBox();
    
    ImGui::SetCursorPosY(MainMeasurements::text_box_input_pos_y_());
    if(ImGui::InputTextWithHint("##", "Type here to chat with friends!", &text_box_data.inputMessage, ImGuiInputTextFlags_EnterReturnsTrue)) {
        if(!text_box_data.inputMessage.empty()) {
            optionalLogHandling(sendMessage());

            // if you type /flag:changeUsername "name" it will auto set your username without adding it to the msgs
            if(text_box_data.inputMessage.starts_with(settings_buffer_flags._change_username)) {
                user_data.localUserName = text_box_data.inputMessage.substr(sizeof(settings_buffer_flags._change_username));
            } else if(!TextBox::remoteSettingsApplier(text_box_data.inputMessage)) { // if the input message is not a flag then add to chat
                text_box_data.messagesVec.emplace_back(std::format("[{}] {}", user_data.localUserName, text_box_data.inputMessage)); // add to shared vec
            }

            std::println("You sent {}", text_box_data.inputMessage);
            text_box_data.inputMessage.clear();
        }
        
        ImGui::SetKeyboardFocusHere(-1); // Ensure user's cursor is on the input box after entering a value.
    }
    
    ImGui::End();
}

void TextBox::textBox() {
    ImGui::BeginChild("Actual textbox", ImVec2(MainMeasurements::text_box_width_(), MainMeasurements::text_box_height_()), true);
    
    optionalLogHandling(receiveMessage());
    text_box_data.buffer.clear(); // clear stale vals
    // Display client and server messages together
    for(const auto& messages : text_box_data.messagesVec) {
        ImGui::TextUnformatted(messages.c_str());
    }

    ImGui::EndChild();
}

void TextBox::sendUsername() {
    if(!chat_room_flags._send_user_name) {
        return;
    }
    
    // if it is the server and the other username is not empty we can assume that we already have done a username handshake
    if(chat_room_flags._is_server && !user_data.otherUserName.empty()) {
        return;
    }

    chat_room_flags._send_user_name = false;
    Connection::sendMessage(user_data.localUserName.data(), user_data.localUserName.length());
    std::println("Sent: {}", user_data.localUserName);
    if(chat_room_flags._is_server) {
        chat_room_flags._receive_user_name = true;
    } else if(chat_room_flags._is_client) {
        chat_room_flags._user_name_exchange_finished = true; // client always sends their username last
    }
}

void TextBox::receiveUsername() {
    if(!chat_room_flags._receive_user_name || !user_data.otherUserName.empty()) {
        return;
    }

    chat_room_flags._receive_user_name = false;
    user_data.otherUserName = Connection::recvMessage().data();
    std::println("Received {}", user_data.otherUserName);

    if(chat_room_flags._is_client) {
        chat_room_flags._send_user_name = true;
    } else if(chat_room_flags._is_server) {
        chat_room_flags._user_name_exchange_finished = true; // server always receives username last
    }
}

void TextBox::sendChatRoomName() {
    if(!chat_room_flags._send_chat_room_name) {
        return;
    }

    chat_room_flags._send_chat_room_name = false;
    
    if(chat_room_flags._is_server) {
        Connection::sendMessage(text_box_data.chatRoomName.data(), text_box_data.chatRoomName.length());
        chat_room_flags._send_user_name = true;
    }
    
    std::println("Sent chatroom name: {}", text_box_data.chatRoomName);
}

void TextBox::receiveChatRoomName() {
    if(!chat_room_flags._receive_chat_room_name) {
        return;
    }
    
    chat_room_flags._receive_chat_room_name = false;
    
    if(chat_room_flags._is_client) {
        std::array<char, MainTextDataConstants::BUFFERSIZE> msg = Connection::recvMessage();
        text_box_data.chatRoomName = msg.data();
        chat_room_flags._receive_user_name = true;
    }

    std::println("Received chatroom name: {}", text_box_data.chatRoomName);
}

std::optional<std::string> TextBox::sendMessage() {
    if(!Connection::sendMessage(text_box_data.inputMessage.data(), text_box_data.inputMessage.length())) {
        return std::nullopt;
    }

    // log the local user changing their username
    if(text_box_data.inputMessage.starts_with(settings_buffer_flags._change_username)) {
        const std::string newUser = text_box_data.inputMessage.substr(sizeof(settings_buffer_flags._change_username));
        return std::format("[SUCCESS]: User [{}] changed their username to: '{}'", user_data.localUserName, newUser);
    }

    return std::format("[SUCCESS]: User [{}] sent: '{}' to [{}]", user_data.localUserName, text_box_data.inputMessage, user_data.otherUserName);
}

std::optional<std::string> TextBox::receiveMessage() {
    const bool connected = chat_room_flags._is_server || chat_room_flags._is_client;
    if(connected && !chat_room_flags._user_name_exchange_finished) {
        return std::nullopt; // username handshake in progress
    }

    if(!Connection::hasIncomingMessage()) {
        return std::nullopt;
    }

    std::array<char, MainTextDataConstants::BUFFERSIZE> msg = Connection::recvMessage();
    text_box_data.buffer = msg.data();

    if(text_box_data.buffer.empty()) {
        return std::nullopt;
    }
    
    std::println("You received {}", text_box_data.buffer);
    if(TextBox::remoteSettingsApplier(text_box_data.buffer)) {
        text_box_data.buffer.clear();
        return std::nullopt;
    }

    text_box_data.messagesVec.emplace_back(std::format("[{}] {}", user_data.otherUserName, text_box_data.buffer)); // add to shared vec
    return std::format("[SUCCESS]: User [{}] received: '{}' from [{}]", user_data.localUserName, text_box_data.buffer, user_data.otherUserName);
}

bool TextBox::remoteSettingsApplier(std::string_view msg) {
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
            optionalLogHandling(std::optional<std::string>(std::format("[SUCCESS]: User [{}] changed their username to: '{}'", oldOtherUsernameForComparison,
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