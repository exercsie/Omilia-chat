#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "TextBox.hpp"
#include "../Dependencies/imgui/misc/cpp/imgui_stdlib.h"

#include <array>            // std::array
#include <cstddef>          // std::size_t
#include <print>            // std::println
#include <string>           // std::string
#include <vector>           // std::vector

void TextBox::TextBoxMainView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_main_view_width_(), MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Text Box", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoTitleBar);

    Options::showChatRoomName();
    sendChatRoomName();
    receiveChatRoomName();
    std::size_t inputMsgCounter{};
    textBox();
    
    ImGui::SetCursorPosY(MainMeasurements::text_box_input_pos_y_());
    if(ImGui::InputTextWithHint("##", "Type here to chat with friends!", &text_box_data.inputMessage, ImGuiInputTextFlags_EnterReturnsTrue)) {
        if(!text_box_data.inputMessage.empty()) {
            sendMessage();

            if(!Connection::remoteSettingsApplier(text_box_data.inputMessage)) {
                text_box_data.sentMsgsVec.emplace_back(text_box_data.inputMessage);
                text_box_data.messagesVec.emplace_back(text_box_data.inputMessage);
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
    
    receiveMessage();

    // Display client and server messages together
    for(const auto& messages : text_box_data.messagesVec) {
        ImGui::TextUnformatted(messages.c_str());
    }

    // Display sent messages
    /*for(const auto& inputMessages : text_box_data.sentMsgsVec) {
        ImGui::TextUnformatted(inputMessages.c_str());
    }

    // display received message
    for(const auto& receivedMessages : text_box_data.recvdMsgsVec) {
        ImGui::TextUnformatted(receivedMessages.c_str());
    }*/

    ImGui::EndChild();
}

void TextBox::sendChatRoomName() {
    if(chat_room_flags._send_chat_room_name) {
        if(chat_room_flags._is_server) {
            Connection::sendMessage(text_box_data.chatRoomName.data(), text_box_data.chatRoomName.length());
        }
        
        chat_room_flags._send_chat_room_name = false;
    }
}

void TextBox::receiveChatRoomName() {
    if(chat_room_flags._receive_chat_room_name) {
        if(chat_room_flags._is_client) {
            std::array<char, MainTextDataConstants::BUFFERSIZE> msg = Connection::recvMessage();
            text_box_data.chatRoomName = msg.data();
        }

        chat_room_flags._receive_chat_room_name = false;
    }
}

void TextBox::sendMessage() {
    Connection::sendMessage(text_box_data.inputMessage.data(), text_box_data.inputMessage.length());
}

void TextBox::receiveMessage() {
    if(!Connection::hasIncomingMessage()) {
        return;
    }

    std::array<char, MainTextDataConstants::BUFFERSIZE> msg = Connection::recvMessage();
    text_box_data.buffer = msg.data();

    if(text_box_data.buffer.empty()) {
        return;
    }
    
    std::println("You received {}", text_box_data.buffer);
    if(Connection::remoteSettingsApplier(text_box_data.buffer)) {
        return;
    }
    text_box_data.messagesVec.emplace_back(text_box_data.buffer);
    text_box_data.recvdMsgsVec.emplace_back(text_box_data.buffer);
}