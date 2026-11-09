#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "TextBox.hpp"

#include <array>            // std::array
#include <cstring>          // std::memcpy
#include <cstddef>          // std::size_t
#include <print>            // std::println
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
    if(ImGui::InputTextWithHint("##", "Type here to chat with friends!", text_box_data.buffer, sizeof(text_box_data.buffer), ImGuiInputTextFlags_EnterReturnsTrue)) {
        if(text_box_data.buffer[0] != '\0') {
            if(std::strcmp(text_box_data.buffer, "/clear") == 0) {
                sendMessage();
                Options::clearChat();
            } else {
                text_box_data.inputMsgsVec.emplace_back(text_box_data.buffer);
                sendMessage();
            }

            std::println("You sent {}", text_box_data.buffer);
            text_box_data.buffer[0] = '\0';
        }
        
        ImGui::SetKeyboardFocusHere(-1); // Ensure user's cursor is on the input box after entering a value.
    }
    
    ImGui::End();
}

void TextBox::textBox() {
    ImGui::BeginChild("Actual textbox", ImVec2(MainMeasurements::text_box_width_(), MainMeasurements::text_box_height_()), true);
    
    receiveMessage();

    // Display sent messages
    for(const auto& inputMessages : text_box_data.inputMsgsVec) {
        ImGui::TextUnformatted(inputMessages.c_str());
    }

    // display received message
    for(const auto& receivedMessages : text_box_data.outputMsgsVec) {
        ImGui::TextUnformatted(receivedMessages.c_str());
    }

    ImGui::EndChild();
}

void TextBox::sendChatRoomName() {
    if(chat_room_flags._send_chat_room_name) {
        if(chat_room_flags._is_server) {
            Connection::sendMessage(text_box_data.chatRoomName, sizeof(text_box_data.chatRoomName));
        }
        
        chat_room_flags._send_chat_room_name = false;
    }
}

void TextBox::receiveChatRoomName() {
    if(chat_room_flags._receive_chat_room_name) {
        if(chat_room_flags._is_client) {
            std::array<char, 256> msg = Connection::recvMessage();
            std::memcpy(text_box_data.chatRoomName, msg.data(), 15);
            text_box_data.chatRoomName[15] = '\0';
        }

        chat_room_flags._receive_chat_room_name = false;
    }
}

void TextBox::sendMessage() {
    std::array<char, 256> msg{};
    std::memcpy(msg.data(), text_box_data.buffer, std::strlen(text_box_data.buffer));
    Connection::sendMessage(msg.data(), msg.size());
}

void TextBox::receiveMessage() {
    if(!Connection::hasIncomingMessage()) {
        return;
    }

    std::array<char, 256> msg = Connection::recvMessage();
    std::memcpy(text_box_data.outputBuffer, msg.data(), 255);
    text_box_data.outputBuffer[255] = '\0';

    std::string receivedMsg = text_box_data.outputBuffer;

    if(receivedMsg.empty()) {
        return;
    }
    
    std::println("You received {}", receivedMsg);
    if(Connection::remoteSettingsApplier(receivedMsg)) {
        return;
    }

    text_box_data.outputMsgsVec.emplace_back(text_box_data.outputBuffer);
}